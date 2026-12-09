"""Checks a release package for things that must not be published.

    python tools/audit_package.py dist/lanpet-1.0.0-windows-x64.zip [more packages...]
    python tools/audit_package.py --site site/deploy

Looks inside .zip, .tar.gz and .deb packages (and folders), and reports:

  * files that do not belong in a release (build leftovers, editor/OS files, logs, settings,
    keys, reference sheets, check images, internal notes) and anything not on the allowed list
    for that kind of package;
  * text in any file (programs included) that gives away this machine or its owner: the
    user's home folder and user name, local drive paths, the build machine's paths, e-mail
    addresses, private keys, private IP addresses and the asset server's address.

Exit code 1 if anything was found. Run by package-windows.ps1, package-linux.ps1 and
package-source.ps1 before they finish.
"""
import getpass
import io
import os
import re
import socket
import sys
import tarfile
import zipfile

# What a release may contain, per package kind (paths relative to the package's top folder).
ALLOWED = {
    'windows': [r'lanpet\.exe', r'(Qt5\w+|libgcc_s_seh-1|libstdc\+\+-6|libwinpthread-1)\.dll',
                r'(platforms|styles|imageformats)/[\w.-]+\.dll', r'sprites/[\w-]+/([\w]+\.png|pet\.json)',
                r'licenses/.+', r'CHANGELOG\.txt', r'ai-pet-brief\.md', r'\S+\.txt', r'\S+\.bat'],
    'linux': [r'(bin/)?lanpet', r'run\.sh', r'lib/.+', r'plugins/.+', r'sprites/[\w-]+/([\w]+\.png|pet\.json)',
              r'licenses/.+', r'(README|CHANGELOG)[\w.]*', r'ai-pet-brief\.md', r'lanpet\.(desktop|png|svg)',
              r'install\.sh', r'qt\.conf', r'\S+\.txt',
              # .deb payload
              r'(\./)?(usr|opt)/.+', r'(\./)?control(\.tar\.\w+)?', r'debian-binary', r'data\.tar\.\w+',
              r'(\./)?(postinst|prerm|postrm|preinst|md5sums|conffiles)'],
    # the website (site/deploy): pages, styles, fonts, pictures, checksums, the pet-making brief
    'site': [r'index\.html', r'style\.css', r'main\.js', r'favicon\.svg', r'THIRD-PARTY-NOTICES\.txt',
             r'assets/(cover\.jpg|lanpet-promo\.mp4)', r'assets/fonts/[\w-]+\.(ttf|txt)',
             r'assets/pets/[\w-]+/\w+\.png', r'downloads/(SHA256SUMS\.txt|ai-pet-brief\.md|lanpet-[\w.-]+)'],
    'source': [r'(CHANGELOG|README)\.md', r'CMakeLists\.txt', r'build-linux\.sh', r'lanpet\.qrc',
               r'assets/emoji/[\w-]+\.(png|json)', r'docs/.+', r'licenses/.+', r'sprites/[\w-]+/([\w]+\.png|pet\.json)', r'src/.+',
               r'tests/.+', r'third_party/.+', r'tools/.+'],
}
# Never, whatever the kind.
FORBIDDEN_NAMES = re.compile(
    r'(^|/)(\.git|\.vs|\.vscode|\.idea|__pycache__|node_modules|build[\w-]*|dist|out|server-upload)(/|$)'
    r'|\.(pyc|log|ini|tmp|bak|swp|orig|rej|pdb|obj|o|user|DS_Store|key|pem|p12|pfx)$'
    r'|(^|/)(Thumbs\.db|desktop\.ini|\.env|settings\.local\.json|identity[\w.]*|known_peers[\w.]*)$'
    r'|(^|/)sprites/[^/]+/(reference|check|preview)[^/]*$'
    r'|(^|/)\.[^/]+$',  # hidden files (.contact-points.png, .gitignore...)
    re.I)

TEXT_LIMIT = 64 << 20  # bytes scanned per file


def needles():
    """Strings that identify this machine or its owner."""
    out = {}
    user = getpass.getuser()
    home = os.path.expanduser('~')
    for s in {user, os.path.basename(home)}:
        if len(s) >= 4:
            out[s.lower()] = 'user name'
    out[home.replace('\\', '/').lower()] = 'home folder'
    out[home.lower()] = 'home folder'
    try:
        host = socket.gethostname()
        if len(host) >= 4:
            out[host.lower()] = 'computer name'
    except OSError:
        pass
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    out[root.replace('\\', '/').lower()] = 'project folder'
    out[root.lower()] = 'project folder'
    # the asset server (from the website's local settings, which never go into a package)
    cdn = os.path.join(root, 'site', 'cdn.py')
    if os.path.exists(cdn):
        m = re.search(r"HOST\s*=\s*'https?://([^/:']+)[^']*/dl/([^/']+)", open(cdn, encoding='utf-8').read())
        if m:
            out[m.group(1).lower()] = 'asset server address'
            out[m.group(2).lower()] = 'asset server share'
    for extra in os.environ.get('LANPET_AUDIT_EXTRA', '').split(';'):  # more, if needed
        if extra.strip():
            out[extra.strip().lower()] = 'listed private string'
    return out


PATTERNS = [
    (re.compile(rb'[A-Za-z]:[\\/](Users|Documents and Settings)[\\/][^\\/\s"\'<>]{2,}', re.I), 'Windows user folder'),
    (re.compile(rb'/home/[a-z_][\w.-]{2,}/', re.I), 'Linux home folder'),
    (re.compile(rb'\b[A-Z0-9._%+-]+@[A-Z0-9.-]+\.(com|cn|net|org|io|dev)\b', re.I), 'e-mail address'),
    # a real key: the header followed by key data (libraries only carry the bare header text)
    (re.compile(rb'-----BEGIN [A-Z ]*PRIVATE KEY-----\s*[A-Za-z0-9+/=\r\n]{64}'), 'private key'),
    (re.compile(rb'\b(10\.\d{1,3}|192\.168|172\.(1[6-9]|2\d|3[01]))\.\d{1,3}\.\d{1,3}\b'), 'private IP address'),
]
# Known harmless matches: examples in docs, library strings, the test suite's own addresses.
HARMLESS = [
    re.compile(rb'192\.168\.5\.\d+'),           # made-up addresses in screenshots and docs
    re.compile(rb'[A-Za-z]:[\\/]Users[\\/]me', re.I),  # the made-up download folder in the UI previews
    re.compile(rb'[\w.+-]*@(example\.(com|org)|users\.noreply\.github\.com|qt-project\.org|gnu\.org|fsf\.org|'
               rb'trolltech\.com|qt\.io|digia\.com|kde\.org|monocypher\.org|anthropic\.com|lists\.\S+)', re.I),
    re.compile(rb'noreply@\S+', re.I),
    re.compile(rb'bug-\S+@\S+', re.I),
]


def harmless(text):
    return any(h.fullmatch(text) for h in HARMLESS)


def members(path):
    """(name, bytes reader) for every file in a package or folder."""
    if os.path.isdir(path):
        for d, _, files in os.walk(path):
            for f in files:
                full = os.path.join(d, f)
                yield os.path.relpath(full, path).replace('\\', '/'), (lambda p=full: open(p, 'rb').read(TEXT_LIMIT))
    elif path.endswith('.zip'):
        z = zipfile.ZipFile(path)
        for i in z.infolist():
            if not i.is_dir():
                yield i.filename, (lambda n=i.filename: z.read(n)[:TEXT_LIMIT])
    elif path.endswith(('.tar.gz', '.tgz', '.tar')):
        t = tarfile.open(path)
        for m in t.getmembers():
            if m.isfile():
                yield m.name, (lambda m=m: t.extractfile(m).read(TEXT_LIMIT))
    elif path.endswith('.deb'):
        for name, data in ar_members(path):
            yield name, (lambda d=data: d)
            if name.startswith('data.tar') or name.startswith('control.tar'):
                mode = 'r:xz' if name.endswith('.xz') else 'r:gz' if name.endswith('.gz') else 'r:*'
                t = tarfile.open(fileobj=io.BytesIO(data), mode=mode)
                for m in t.getmembers():
                    if m.isfile():
                        yield m.name, (lambda m=m, t=t: t.extractfile(m).read(TEXT_LIMIT))
    else:
        sys.exit('unknown package type: ' + path)


def ar_members(path):
    data = open(path, 'rb').read()
    pos = 8
    while pos + 60 <= len(data):
        head = data[pos:pos + 60]
        name = head[:16].decode().strip().rstrip('/')
        size = int(head[48:58].decode().strip())
        yield name, data[pos + 60:pos + 60 + size]
        pos += 60 + size + (size & 1)


def kind_of(path):
    p = os.path.basename(path).lower()
    if 'source' in p:
        return 'source'
    if 'linux' in p or p.endswith('.deb'):
        return 'linux'
    return 'windows'


# Public addresses that may contain the user name (the GitHub account is the same as the
# Windows user name); they are removed before looking for the user name.
PUBLIC = (b'github.com/herimvane/lanpet',)


def audit(path, kind=None):
    kind = kind or kind_of(path)
    allowed = [re.compile(a) for a in ALLOWED[kind]]
    find = needles()
    if kind == 'site':  # the page loads its video, pictures and downloads from the asset server
        find = {k: v for k, v in find.items() if not v.startswith('asset server')}
    problems = []
    count = 0
    for name, read in members(path):
        count += 1
        rel = name
        # drop the package's own top folder (lanpet-1.0.0-windows-x64/...)
        top = rel.split('/', 1)
        if kind != 'source' and len(top) == 2 and top[0].startswith('lanpet'):
            rel = top[1]
        rel = rel[2:] if rel.startswith('./') else rel
        if FORBIDDEN_NAMES.search(rel):
            problems.append('%s: should not be in a release' % name)
            continue
        if not any(a.fullmatch(rel) for a in allowed):
            problems.append('%s: not on the list of files for a %s package' % (name, kind))
        data = read()
        low = data.lower()
        for public in PUBLIC:
            low = low.replace(public, b'')
        for needle, what in find.items():
            if needle and needle.encode('utf-8') in low or needle.encode('utf-16-le') in low:
                problems.append('%s: contains the %s ("%s")' % (name, what, needle))
        for rx, what in PATTERNS:
            for m in rx.finditer(data):
                if not harmless(m.group(0)):
                    problems.append('%s: contains a %s (%s)' % (name, what, m.group(0)[:60].decode('utf-8', 'replace')))
                    break
    return count, problems


def main():
    args = sys.argv[1:]
    kind = None
    if args[:1] == ['--site']:
        kind, args = 'site', args[1:]
    paths = args
    if not paths:
        sys.exit(__doc__)
    bad = False
    for p in paths:
        count, problems = audit(p, kind)
        print('%s: %d files, %s' % (os.path.basename(p), count, 'OK' if not problems else '%d problem(s)' % len(problems)))
        for line in sorted(set(problems))[:200]:
            print('  ' + line)
        bad = bad or bool(problems)
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
