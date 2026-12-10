# lanpet 回归测试：在本机启动多组 lanpet 实例，自动检查小组（加入、投票、移出、退出、常用名单）、串门回家、邀请/叫回、谢绝来访、
# 断线处理、宠物包同步、传文件、纸条、叫一下/剪贴板/提醒、申请限流、私钥加密迁移、问大家（分身）、群发。
#
#   .\tests\run-tests.ps1                      # 测 build\lanpet.exe
#   .\tests\run-tests.ps1 -Exe dist\lanpet-0.10.1-windows-x64\lanpet.exe
#
# 每个实例用独立的设置目录（--config-dir）和独立端口，不会碰你自己的 lanpet 设置、
# 宠物文件夹和正在运行的 lanpet。测试期间屏幕上会出现几只宠物跑来跑去，约 1 分半钟。
# 全部通过时退出码为 0。
param(
    [string]$Exe = "",
    [switch]$KeepFiles
)
$ErrorActionPreference = "Stop"
$root = Split-Path $PSScriptRoot -Parent
if (-not $Exe) { $Exe = Join-Path $root "build\lanpet.exe" }
$Exe = (Resolve-Path $Exe).Path
$work = Join-Path $env:TEMP ("lanpet-tests-" + (Get-Date -Format "yyyyMMdd-HHmmss"))
New-Item -ItemType Directory -Force $work | Out-Null

$results = New-Object System.Collections.ArrayList
function Check([string]$scenario, [string]$what, [bool]$ok, [string]$detail = "") {
    [void]$results.Add([pscustomobject]@{ Scenario = $scenario; Check = $what; Ok = $ok; Detail = $detail })
    $mark = if ($ok) { "  [通过]" } else { "  [失败]" }
    $color = if ($ok) { "Green" } else { "Red" }
    Write-Host "$mark $scenario - $what $detail" -ForegroundColor $color
}

function Quote([string]$a) { if ($a -match '[\s"]') { '"' + ($a -replace '"', '\"') + '"' } else { $a } }

# One instance. $scenario/$name pick its folder, log and settings; returns the process.
function Start-Lanpet([string]$scenario, [string]$name, [int]$port, [int]$udp, [string[]]$extra) {
    $dir = Join-Path $work "$scenario\$name"
    New-Item -ItemType Directory -Force $dir | Out-Null
    $argv = @("--config-dir", $dir, "--profile", "t", "--name", $name, "--port", "$port",
              "--test-discovery", "${udp}:${udp}", "--window-walking", "off",
              "--log", (Join-Path $work "$scenario\$name.log")) + $extra
    return Start-Process -FilePath $Exe -ArgumentList (($argv | ForEach-Object { Quote $_ }) -join " ") -PassThru
}

function Read-Log([string]$scenario, [string]$name) {
    $f = Join-Path $work "$scenario\$name.log"
    if (Test-Path $f) { return (Get-Content $f -Encoding UTF8 -Raw) } else { return "" }
}

function Wait-All($procs, [int]$seconds) {
    foreach ($p in $procs) {
        if (-not $p.WaitForExit($seconds * 1000)) { try { $p.Kill() } catch {} }
    }
}

function Has([string]$log, [string]$pattern) { return [regex]::IsMatch($log, $pattern) }
function Count([string]$log, [string]$pattern) { return [regex]::Matches($log, $pattern).Count }

Write-Host "lanpet 回归测试"
Write-Host "程序: $Exe"
Write-Host "临时目录: $work"
Write-Host ""

# ---------------------------------------------------------------------------
Write-Host "== 基本检查 =="
$version = (& $Exe --version 2>&1 | Out-String).Trim()
Check "基本" "版本号" ($version -match "^lanpet \d+\.\d+\.\d+") $version

$diag = (& $Exe --diagnose 2>&1 | Out-String)
$fails = @($diag -split "`n" | Where-Object { $_ -match "\[FAIL\]" })
$userRunning = @(Get-Process lanpet -ErrorAction SilentlyContinue | Where-Object { $_.Path -ne $Exe }).Count -gt 0
$realFails = @($fails | Where-Object { -not ($userRunning -and $_ -match "2845[45]") })
Check "基本" "自检 --diagnose" ($realFails.Count -eq 0) ($(if ($realFails.Count -gt 0) { ($realFails | ForEach-Object { $_.Trim() }) -join "；" } elseif ($fails.Count -gt 0) { "（端口被你正在运行的 lanpet 占用，忽略）" } else { "" }))

$sprites = Join-Path (Split-Path $Exe) "sprites"
foreach ($pack in Get-ChildItem $sprites -Directory) {
    & $Exe --check-pet $pack.FullName | Out-Null
    Check "基本" "宠物包 $($pack.Name)" ($LASTEXITCODE -eq 0)
}

$gallery = Join-Path $work "ui.png"
& $Exe --render-ui $gallery | Out-Null
Check "基本" "界面渲染 --render-ui" (($LASTEXITCODE -eq 0) -and (Test-Path $gallery))

& $Exe --profile "regtest-autostart" --test-autostart | Out-Null
Check "基本" "开机启动开关" ($LASTEXITCODE -eq 0)

# a test-only pet pack: a copy of the default one with another id (so its fingerprint differs)
$extraRoot = Join-Path $work "extra-pets"
$testPack = Join-Path $extraRoot "testpet"
New-Item -ItemType Directory -Force $testPack | Out-Null
Copy-Item (Join-Path $sprites "xiaoju\*") $testPack
$manifest = Join-Path $testPack "pet.json"
$json = Get-Content $manifest -Encoding UTF8 -Raw
$json = $json -replace '"id":\s*"[^"]*"', '"id": "testpet"' -replace '"name":\s*"[^"]*"', '"name": "testpet"'
[System.IO.File]::WriteAllText($manifest, $json, (New-Object System.Text.UTF8Encoding($false)))

# a file to send
$sendFile = Join-Path $work "payload.bin"
$bytes = New-Object byte[] (6MB)
(New-Object System.Random 7).NextBytes($bytes)
[System.IO.File]::WriteAllBytes($sendFile, $bytes)

# ---------------------------------------------------------------------------
Write-Host ""
Write-Host "== 第一组：串门回家、谢绝来访、宠物包同步、时钟不一致、传文件、宠物互动（约 45 秒）=="
$procs = @()
$procs += Start-Lanpet "visit" "A" 28611 28711 @("--demo", "--auto-confirm-pairing", "--quit-after", "35")
$procs += Start-Lanpet "visit" "B" 28612 28711 @("--demo", "--pair-with", "A", "--auto-confirm-pairing", "--quit-after", "35")
$procs += Start-Lanpet "closed" "A" 28621 28721 @("--closed", "--auto-confirm-pairing", "--quit-after", "30")
$procs += Start-Lanpet "closed" "B" 28622 28721 @("--demo", "--pair-with", "A", "--auto-confirm-pairing", "--quit-after", "30")
$procs += Start-Lanpet "sync" "A" 28631 28731 @("--sprites", $extraRoot, "--pet-pack", "testpet", "--demo", "--auto-confirm-pairing", "--quit-after", "35")
$procs += Start-Lanpet "sync" "B" 28632 28731 @("--demo", "--pair-with", "A", "--auto-confirm-pairing", "--quit-after", "35")
$download = Join-Path $work "files\received"
# clocks: B shows the same time as A but is set to UTC+0 (its real clock 8 h ahead)
$procs += Start-Lanpet "clock" "A" 28645 28745 @("--test-clock", "0:28800", "--auto-confirm-pairing", "--summon-after", "6", "--quit-after", "35")
$procs += Start-Lanpet "clock" "B" 28646 28745 @("--test-clock", "28800:0", "--pair-with", "A", "--auto-confirm-pairing", "--quit-after", "35")
$procs += Start-Lanpet "files" "A" 28641 28741 @("--demo", "--auto-confirm-pairing", "--send-file", $sendFile, "--quit-after", "40")
$procs += Start-Lanpet "files" "B" 28642 28741 @("--demo", "--pair-with", "A", "--auto-confirm-pairing", "--auto-accept-files", "--download-dir", $download, "--quit-after", "40")
# pets playing: B takes no visitors (so A's pet stays home); A invites B's pet: they greet, and A's pet sees it off
$procs += Start-Lanpet "play" "A" 28647 28747 @("--demo", "--auto-confirm-pairing", "--summon-after", "4", "--test-stay", "20", "--test-play", "12:nuzzle", "--quit-after", "50")
$procs += Start-Lanpet "play" "B" 28648 28747 @("--demo", "--closed", "--pair-with", "A", "--auto-confirm-pairing", "--quit-after", "50")
Wait-All $procs 60

$a = Read-Log "visit" "A"; $b = Read-Log "visit" "B"
Check "串门" "B 核对数字后加入 A 的小组" ((Has $b "group: I joined") -and (Has $a "group: B joined"))
Check "串门" "两边各有自己的宠物" ((Has $a "pet spawned here") -and (Has $b "pet spawned here"))
Check "串门" "A 的宠物去 B 家做客" ((Has $a "handoff accepted by B") -and (Has $b "guest arrived: A"))
Check "串门" "做客结束后回到 A" ((Has $b "guest going home: A") -and (Has $a "pet came home from B"))
Check "串门" "B 的宠物也能来 A 家" (Has $a "guest arrived: B")

$a = Read-Log "closed" "A"; $b = Read-Log "closed" "B"
Check "谢绝来访" "谢绝来访时没有宠物过来" ((Has $b "group: I joined") -and -not (Has $a "guest arrived") -and -not (Has $b "knocking on .* visit"))

$a = Read-Log "sync" "A"; $b = Read-Log "sync" "B"
Check "同步" "B 从 A 拉取来做客宠物的样子" (Has $b "petsync: got testpet")
Check "同步" "来做客的宠物换上同步来的样子" (Has $b "yard: a guest now wears testpet")
Check "同步" "B 自己的宠物不受影响" (-not (Has $b "now wearing testpet"))

# B's clock is 8 hours ahead (same time shown, other time zone): they work together anyway
$a = Read-Log "clock" "A"; $b = Read-Log "clock" "B"
Check "时钟" "时钟差 8 小时，A 自动对时后邀请成功" ((Has $a "peerlink: the clock of .* is 28800 s ahead of ours: adjusted") -and (Has $b "going to visit A") -and -not (Has $a "invite refused"))
Check "时钟" "反方向 B 也自动对时，宠物到了 A" ((Has $b "peerlink: the clock of .* is -28800 s ahead of ours: adjusted") -and (Has $a "guest arrived: B"))

$b = Read-Log "files" "B"
$got = Join-Path $download "payload.bin"
$same = (Test-Path $got) -and ((Get-FileHash $got).Hash -eq (Get-FileHash $sendFile).Hash)
Check "传文件" "6 MB 文件收到且内容一致" $same
Check "传文件" "日志记录接收完成" (Has $b "files: received")

$a = Read-Log "play" "A"
Check "互动" "客人来了，两只宠物走到一起打招呼" ((Has $a "guest arrived: B") -and (Has $a "play: greet .* & B家的") -and (Has $a "play: done greet"))
Check "互动" "蹭蹭：一只把脸贴到另一只的脸颊上（贴进去 0～9 像素）" ((Has $a "play: done nuzzle") -and (Has $a "play: touch nose-cheek(Left)? gap -?[0-9] px"))
Check "互动" "客人回家，自己的宠物送别" ((Has $a "guest going home: B") -and (Has $a "play: farewell"))

# ---------------------------------------------------------------------------
Write-Host ""
Write-Host "== 第二组：纸条、截图、叫一下/剪贴板/提醒、邀请/叫回、断线处理、申请限流、私钥迁移（约 80 秒）=="
$procs = @()
$procs += Start-Lanpet "note" "A" 28651 28751 @("--demo", "--auto-confirm-pairing", "--send-note", "hello-from-test", "--quit-after", "35")
$procs += Start-Lanpet "note" "B" 28652 28751 @("--demo", "--pair-with", "A", "--auto-confirm-pairing", "--quit-after", "35")
# a screenshot as a note: B's pet carries a photo to A, where it is stuck on with its picture kept
$procs += Start-Lanpet "photo" "A" 28655 28755 @("--demo", "--auto-confirm-pairing", "--quit-after", "40")
$procs += Start-Lanpet "asksnap" "A" 28657 28756 @("--auto-confirm-pairing", "--test-ask-snapshot", "8:show-me-the-error", "--quit-after", "30")
$procs += Start-Lanpet "asksnap" "B" 28658 28756 @("--pair-with", "A", "--auto-confirm-pairing", "--quit-after", "30")
$procs += Start-Lanpet "photo" "B" 28656 28755 @("--demo", "--pair-with", "A", "--auto-confirm-pairing", "--test-photo", "6:photo-caption", "--quit-after", "40")
$procs += Start-Lanpet "courier" "A" 28661 28761 @("--auto-confirm-pairing", "--test-nudge", "test-nudge", "--test-clip", "test-clip-text", "--test-reminder", "3:test-reminder:peer", "--quit-after", "20")
$procs += Start-Lanpet "courier" "B" 28662 28761 @("--pair-with", "A", "--auto-confirm-pairing", "--quit-after", "20")
# a repeating reminder for myself: the pet comes over with it, and the next one is set
$procs += Start-Lanpet "remind" "A" 28663 28762 @("--demo", "--test-reminder", "2:test-self-reminder", "--test-reminder-repeat", "every:30", "--quit-after", "25")

# a note while the pet is out: B's pet is invited over to A; at 22 s B writes A a note. The pet
# is called home first, then must carry it back to A (once it went to B's own screen).
$procs += Start-Lanpet "awaynote" "A" 28665 28765 @("--auto-confirm-pairing", "--summon-after", "4", "--test-stay", "90", "--quit-after", "75")
$procs += Start-Lanpet "awaynote" "B" 28666 28765 @("--pair-with", "A", "--auto-confirm-pairing", "--test-note", "22:note-while-away", "--quit-after", "75")
# invite + recall: A invites B's pet at 6 s, B calls it home at 24 s
$procs += Start-Lanpet "invite" "A" 28671 28771 @("--auto-confirm-pairing", "--summon-after", "6", "--quit-after", "48")
$procs += Start-Lanpet "invite" "B" 28672 28771 @("--pair-with", "A", "--auto-confirm-pairing", "--test-recall", "24", "--quit-after", "48")
# a visitor's menu: A writes to B through B's visiting pet, then sees it off
$procs += Start-Lanpet "guestmenu" "A" 28677 28774 @("--demo", "--auto-confirm-pairing", "--summon-after", "4", "--test-stay", "40", "--test-guest-note", "10:note-via-guest-menu", "--test-guest-home", "18", "--quit-after", "35")
$procs += Start-Lanpet "guestmenu" "B" 28678 28774 @("--demo", "--closed", "--pair-with", "A", "--auto-confirm-pairing", "--quit-after", "35")
# host crash: B's pet is visiting A when A dies; owner offline: B dies while its pet is at A
$crashA = Start-Lanpet "crash" "A" 28673 28772 @("--auto-confirm-pairing", "--summon-after", "6")
$procs += Start-Lanpet "crash" "B" 28674 28772 @("--pair-with", "A", "--auto-confirm-pairing", "--quit-after", "40")
$procs += Start-Lanpet "owner" "A" 28675 28773 @("--auto-confirm-pairing", "--summon-after", "6", "--quit-after", "40")
$ownerB = Start-Lanpet "owner" "B" 28676 28773 @("--pair-with", "A", "--auto-confirm-pairing")

# rate limit: a lone instance flooded with pairing requests
$flood = Start-Lanpet "ratelimit" "A" 28681 28781 @("--quit-after", "12")
$procs += $flood

# key migration: an old-style settings file with the private key in the clear
$migDir = Join-Path $work "migrate\A"
New-Item -ItemType Directory -Force (Join-Path $migDir "lanpet") | Out-Null
$secret = [Convert]::ToBase64String((1..32 | ForEach-Object { [byte](Get-Random -Maximum 256) }))
$ini = "[General]`r`nid=99999999-0000-0000-0000-000000000001`r`nname=A`r`n`r`n[identity]`r`nsecret=$secret`r`n"
[System.IO.File]::WriteAllText((Join-Path $migDir "lanpet\lanpet-t.ini"), $ini, (New-Object System.Text.UTF8Encoding($false)))
$procs += Start-Lanpet "migrate" "A" 28691 28791 @("--quit-after", "3")

Start-Sleep -Seconds 4
$replies = @()
for ($i = 0; $i -lt 5; $i++) {
    try {
        $client = New-Object System.Net.Sockets.TcpClient("127.0.0.1", 28681)
        $stream = $client.GetStream()
        $rnd = New-Object byte[] 32; (New-Object System.Random).NextBytes($rnd)
        $pk = [Convert]::ToBase64String($rnd); (New-Object System.Random).NextBytes($rnd)
        $commit = [Convert]::ToBase64String($rnd)
        $line = "{""type"":""pair-start"",""from"":""flood$i"",""fromId"":""flood-$i"",""pk"":""$pk"",""spk"":""$pk"",""commit"":""$commit""}`n"
        $out = [System.Text.Encoding]::UTF8.GetBytes($line)
        $stream.Write($out, 0, $out.Length)
        $reader = New-Object System.IO.StreamReader($stream, [System.Text.Encoding]::UTF8)
        $replies += ($reader.ReadLine() | ConvertFrom-Json).type
        $client.Close()
    } catch { $replies += "error" }
}
$okCount = @($replies | Where-Object { $_ -eq "pair-ok" }).Count
$rejCount = @($replies | Where-Object { $_ -eq "reject" }).Count
Check "限流" "1 分钟内同一地址只接受 3 次加入申请" (($okCount -eq 3) -and ($rejCount -eq 2)) "（接受 $okCount，拒绝 $rejCount）"

Start-Sleep -Seconds 21                    # the invited pet has arrived at A by now
try { $crashA.Kill() } catch {}
try { $ownerB.Kill() } catch {}
Wait-All $procs 80

$a = Read-Log "awaynote" "A"; $b = Read-Log "awaynote" "B"
Check "纸条" "宠物在别人家时写纸条：先叫回来，再送到 A，不会贴给自己" ((Has $b "carrying a note to A : note-while-away") -and (Has $a "note delivered from B : note-while-away") -and -not (Has $b "note delivered from"))
$a = Read-Log "note" "A"; $b = Read-Log "note" "B"
Check "纸条" "纸条送到并贴在 B 的屏幕上" (Has $b "notes: stuck a note from A")
$a = Read-Log "photo" "A"; $b = Read-Log "photo" "B"
$photos = @(Get-ChildItem (Join-Path $work "photo\A\lanpet\lanpet-t-photos") -File -ErrorAction SilentlyContinue)
Check "截图" "截图当照片纸条送到 A：贴出带图片的便签，图片存在本机" ((Has $b "carrying a photo to A : 720 x 420 photo-caption") -and (Has $a "photo delivered from B : 720 x 420 photo-caption") -and (Has $a "notes: stuck a photo note from B") -and ($photos.Count -eq 1))
$a = Read-Log "asksnap" "A"; $b = Read-Log "asksnap" "B"
Check "截图" "请人截图：B 收到 A 的请求（B 同意并自己框选后才会截）" ((Has $a "courier: asked B for a screenshot : show-me-the-error") -and (Has $b "courier: screenshot asked by A : show-me-the-error"))

$b = Read-Log "courier" "B"
Check "即时消息" "收到叫一下" (Has $b "courier: nudge from A")
Check "即时消息" "收到剪贴板文字" (Has $b "courier: clipboard \(text\) from A")
Check "即时消息" "到点触发提醒" (Has $b "courier: reminder fired: test-reminder")
$a = Read-Log "remind" "A"
Check "提醒" "到点时宠物走过来，提醒卡片出现在它旁边" ((Has $a "courier: reminder fired: test-self-reminder") -and (Has $a "reminder: the pet comes over") -and (Has $a "reminder: the pet is here") -and (Has $a "courier: reminder card shown next to the pet"))
Check "提醒" "重复提醒：提醒后自动定好下一次" (Has $a "courier: reminder repeats, next at .* : test-self-reminder")

$a = Read-Log "invite" "A"; $b = Read-Log "invite" "B"
Check "邀请" "A 邀请 B 的宠物过来玩" ((Has $a "yard: invited the pet of B") -and (Has $a "guest arrived: B"))
Check "叫回" "B 把自己的宠物叫回家" ((Has $b "yard: called the pet home from A") -and (Has $b "pet came home from A"))

$a = Read-Log "guestmenu" "A"; $b = Read-Log "guestmenu" "B"
Check "客人菜单" "右键客人送纸条：送给它的主人 B" ((Has $a "carrying a note to B : note-via-guest-menu") -and (Has $b "note delivered from A : note-via-guest-menu"))
Check "客人菜单" "送它回家：客人马上回到 B" ((Has $a "guest sent home: B") -and (Has $a "guest going home: B") -and (Has $b "pet came home from A"))

$b = Read-Log "crash" "B"
Check "断线" "做客的电脑崩溃后宠物自己回家" ((Has $b "guest arrived|handoff accepted by A") -and (Has $b "which went away: it comes home"))
$a = Read-Log "owner" "A"
Check "断线" "主人电脑离线后客人宠物消失" ((Has $a "guest arrived: B") -and (Has $a "guest vanished: B \( owner offline \)"))

$f = Read-Log "ratelimit" "A"
Check "限流" "日志记录被拒的请求" (Has $f "pairing: ignored a request")

$migIni = Get-Content (Join-Path $migDir "lanpet\lanpet-t.ini") -Raw
Check "私钥" "明文私钥迁移为 DPAPI 加密" (($migIni -match "secretDpapi=") -and ($migIni -notmatch "(?m)^secret="))

# ---------------------------------------------------------------------------
Write-Host "== 第三组：在窗口上走（约 25 秒，会弹出一个测试窗口）=="
# tests\ledge-window.ps1 shows a window, creeps it right, jumps it down, then closes it.
$ledgeDir = Join-Path $work "ledge"
New-Item -ItemType Directory -Force $ledgeDir | Out-Null
$formLog = Join-Path $ledgeDir "form.log"
$form = Start-Process powershell -PassThru -ArgumentList ("-NoProfile -ExecutionPolicy Bypass -File " +
    (Quote (Join-Path $PSScriptRoot "ledge-window.ps1")) + " -Log " + (Quote $formLog))
for ($i = 0; $i -lt 100 -and -not ((Test-Path $formLog) -and (Select-String -Path $formLog -Pattern "shown" -Quiet)); $i++) { Start-Sleep -Milliseconds 100 }
$w = Start-Lanpet "ledge" "W" 28699 28799 @("--window-walking", "on", "--trace-actions",
    "--test-ledge-drop", "3:lanpet-ledge-test", "--test-ledge-drop", "15:lanpet-ledge-test", "--quit-after", "22")
Wait-All @($w) 30
if (-not $form.HasExited) { Stop-Process -Id $form.Id -ErrorAction SilentlyContinue }
$wl = Read-Log "ledge" "W"
Check "窗口" "支持在窗口上走" (Has $wl "window walking: on")
Check "窗口" "掉到窗口顶上并站住" ((Count $wl "ledge: landed on a window top") -ge 2) "（落到窗口上 $(Count $wl 'ledge: landed on a window top') 次）"
Check "窗口" "窗口慢慢移动时跟着走" ((Count $wl "ledge: riding along") -ge 5) "（跟随 $(Count $wl 'ledge: riding along') 次）"
Check "窗口" "窗口猛地移动或关闭时掉下来" ((Count $wl "ledge: fell off a window") -ge 2) "（掉下 $(Count $wl 'ledge: fell off a window') 次）"

# ---------------------------------------------------------------------------
Write-Host "== 第四组：问大家，小组投票（约 70 秒）=="
# group: A creates "office"; B joins at once (A alone decides); C needs B's vote too.
# A saves a list, proposes removing C (B agrees), B leaves; C applies again and is refused (24 h).
$gA = Start-Lanpet "group" "A" 28681 28781 @("--create-group", "office", "--auto-confirm-pairing", "--test-vote", "yes",
    "--test-list", "14:lunch:B,C", "--test-kick", "20:C", "--quit-after", "60")
$gB = Start-Lanpet "group" "B" 28682 28781 @("--pair-with", "A", "--auto-confirm-pairing", "--test-vote", "yes",
    "--test-leave", "36", "--quit-after", "60")
# A asks itself (answers at once) and B; B answers only after the pet has moved on (5 s wait),
# so its answer goes straight to A.
$procs = @()
$procs += Start-Lanpet "poll" "A" 28671 28771 @("--demo", "--auto-confirm-pairing", "--poll-wait", "5",
    "--test-poll-answer", "0@800", "--test-poll", "12:lunch?|rice|noodles|hotpot", "--quit-after", "70")
$procs += Start-Lanpet "poll" "B" 28672 28771 @("--demo", "--pair-with", "A", "--auto-confirm-pairing", "--poll-wait", "5",
    "--test-poll-answer", "1@32000", "--quit-after", "70")
Start-Sleep -Seconds 4
$gC = Start-Lanpet "group" "C" 28683 28781 @("--pair-with", "A", "--auto-confirm-pairing", "--test-vote", "yes", "--quit-after", "26")
Wait-All @($gC) 40
$gC2 = Start-Lanpet "group" "C" 28683 28781 @("--pair-with", "A", "--auto-confirm-pairing", "--quit-after", "8")
Wait-All $procs 90
Wait-All @($gA, $gB, $gC2) 30
$ga = Read-Log "group" "A"; $gb = Read-Log "group" "B"; $gc = Read-Log "group" "C"
Check "小组" "B 申请后马上加入（组里只有 A）" ((Has $gb "group: I joined office") -and (Has $ga "group: B joined"))
Check "小组" "C 申请要 B 投票，过半后加入" ((Has $gb "group: voted yes on join C") -and (Has $gc "group: I joined office"))
Check "小组" "常用名单同步" (Has $ga "group: list lunch has 2 computers")
Check "小组" "提议移出 C，B 同意后移出，C 收到通知" ((Has $gb "group: voted yes on kick C") -and (Has $ga "group: C was removed") -and (Has $gc "group: I was removed from office"))
Check "小组" "被移出的电脑 24 小时内不能再申请" (Has $ga "pairing: refused a request from C : 被移出小组不到 24 小时")
Check "小组" "B 退出小组，A 知道" ((Has $gb "group: left office") -and (Has $ga "group: B left"))
$pa = Read-Log "poll" "A"; $pb = Read-Log "poll" "B"
Check "问大家" "发起的电脑自己也回答，记下答案" ((Has $pa "poll: question card shown") -and (Has $pa "poll: vote from A : 0"))
Check "问大家" "分身同时去问 B，B 弹出问题卡片" ((Has $pa "poll: a clone went to B") -and (Has $pb "a clone of A came in with a question") -and (Has $pb "poll: question card shown"))
Check "问大家" "B 没及时回答，分身先走" ((Has $pb "poll: no answer here in time") -and (Has $pb "clone done: A"))
Check "问大家" "到时间 A 先展示结果" ((Has $pa "poll: finished, 1 answers") -and (Has $pa "poll: results shown"))
Check "问大家" "B 后来的回答直接送到 A，更新结果" ((Has $pb "poll: sent a vote to A") -and (Has $pa "poll: late vote from B : 1"))

# ---------------------------------------------------------------------------
Write-Host "== 第五组：群发（约 50 秒）=="
# A broadcasts at 15 s (B online, C offline) and tries again at 17 s (too soon). C comes back with
# 免打扰 on, gets it quietly, turns 免打扰 off: the clone comes. B and C read it: receipts.
$bA = Start-Lanpet "bcast" "A" 28691 28791 @("--create-group", "office", "--auto-confirm-pairing", "--test-vote", "yes",
    "--test-broadcast", "15:hello everyone", "--test-broadcast", "17:again", "--quit-after", "50")
$bB = Start-Lanpet "bcast" "B" 28692 28791 @("--pair-with", "A", "--auto-confirm-pairing", "--test-vote", "yes",
    "--test-read-after", "2000", "--quit-after", "50")
Start-Sleep -Seconds 3
$bC = Start-Lanpet "bcast" "C" 28693 28791 @("--pair-with", "A", "--auto-confirm-pairing", "--test-vote", "yes", "--quit-after", "9")
Wait-All @($bC) 20
Start-Sleep -Seconds 8
$bC2 = Start-Lanpet "bcast" "C" 28693 28791 @("--quiet", "--test-quiet-off", "10", "--test-read-after", "2000", "--quit-after", "25")
Wait-All @($bA, $bB, $bC2) 60
$ba = Read-Log "bcast" "A"; $bb = Read-Log "bcast" "B"; $bc = Read-Log "bcast" "C"
Check "群发" "分身把群发送到在线的 B，贴成便签" ((Has $ba "broadcast: delivered to B") -and (Has $bb "a clone of A came in with a broadcast") -and (Has $bb "notes: stuck a note from A（群发）"))
Check "群发" "B 读了，A 收到已读回执" (Has $ba "broadcast: B read it")
Check "群发" "1 分钟内只能群发一次" (Has $ba "broadcast: not sent: 1 分钟内只能群发一次")
Check "群发" "不在线的 C 上线后补发" ((Has $ba "broadcast: resending to C") -and (Has $ba "broadcast: delivered to C"))
Check "群发" "免打扰时先收着，关掉后分身再来" ((Has $bc "kept quietly") -and (Has $bc "bringing 1 held while 免打扰") -and (Has $bc "a clone of A came in with a broadcast"))
Check "群发" "补发的也有已读回执" (Has $ba "broadcast: C read it")

# ---------------------------------------------------------------------------
Write-Host ""
$failed = @($results | Where-Object { -not $_.Ok })
$report = Join-Path $work "report.txt"
$results | Format-Table -AutoSize | Out-String -Width 200 | Out-File $report -Encoding utf8
if ($failed.Count -eq 0) {
    Write-Host ("全部通过（{0} 项）" -f $results.Count) -ForegroundColor Green
} else {
    Write-Host ("{0} 项失败，共 {1} 项。日志在 {2}" -f $failed.Count, $results.Count, $work) -ForegroundColor Red
}
Write-Host "报告: $report"
if ($failed.Count -eq 0 -and -not $KeepFiles) {
    # keep only the report
    Get-ChildItem $work -Exclude "report.txt" | Remove-Item -Recurse -Force -ErrorAction SilentlyContinue
}
exit $failed.Count
