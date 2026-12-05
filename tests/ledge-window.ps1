param([int]$X = 300, [int]$Y = 400, [string]$Log)
# A test window for lanpet's window walking. Timeline (seconds after showing):
#   0  shown at (X, Y), 1200x600 device pixels
#   9-11 creeps right 4 px every 50 ms (the pet should ride along)
#   13 jumps 400 px down (the pet should fall off)
#   20 closes (the pet, dropped on it again at 16 s, should fall off)
Add-Type -Name D -Namespace W -MemberDefinition @'
[DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
[DllImport("kernel32.dll")] public static extern System.IntPtr GetConsoleWindow();
[DllImport("user32.dll")] public static extern bool ShowWindow(System.IntPtr h, int cmd);
'@
[W.D]::SetProcessDPIAware() | Out-Null
[W.D]::ShowWindow([W.D]::GetConsoleWindow(), 0) | Out-Null # hide this console (not -WindowStyle Hidden: that hides the form too)
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
$f = New-Object System.Windows.Forms.Form
$f.Text = "lanpet-ledge-test"
$f.StartPosition = "Manual"
$f.Location = New-Object System.Drawing.Point($X, $Y)
$f.Size = New-Object System.Drawing.Size(1200, 600)
$f.TopMost = $true
$f.BackColor = [System.Drawing.Color]::FromArgb(235, 238, 242)
$sw = [System.Diagnostics.Stopwatch]::StartNew()
$t = New-Object System.Windows.Forms.Timer
$t.Interval = 50
$script:jumped = $false
$t.Add_Tick({
    $s = $sw.Elapsed.TotalSeconds
    if ($s -ge 9 -and $s -lt 11) { $f.Left += 4 }
    if ($s -ge 13 -and -not $script:jumped) { $script:jumped = $true; $f.Top += 400; Add-Content $Log "$(Get-Date -Format HH:mm:ss.fff) form: jumped at $([int]$s)s" }
    if ($s -ge 20) { Add-Content $Log "$(Get-Date -Format HH:mm:ss.fff) form: closing"; $t.Stop(); $f.Close() }
})
$f.Add_Shown({ $t.Start(); Add-Content $Log "$(Get-Date -Format HH:mm:ss.fff) form: shown at $($f.Location)" })
[System.Windows.Forms.Application]::Run($f)
