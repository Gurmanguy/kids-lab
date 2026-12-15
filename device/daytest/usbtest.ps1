# Kids Lab · Day-1 USB test: hello, then 16 KB in 32 chunks of 512 bytes (base64, one line each, wait for the ack),
# then the device's stats. Usage: powershell -File usbtest.ps1 [COM3]
param([string]$Port = "COM3")
$p = New-Object System.IO.Ports.SerialPort $Port, 115200
$p.DtrEnable = $false; $p.RtsEnable = $false; $p.ReadTimeout = 3000; $p.NewLine = "`n"
$p.Open()
Start-Sleep -Milliseconds 2500   # opening the port can reboot the board; give it time to boot
$p.DiscardInBuffer()
function Get-Reply([string]$prefix) { while ($true) { $l = $p.ReadLine().Trim(); if ($l.StartsWith($prefix)) { return $l } } }
$p.WriteLine("hello"); Write-Output (Get-Reply '{"t":"hello"')
$data = New-Object byte[] 512; (New-Object Random 1).NextBytes($data); $b64 = [Convert]::ToBase64String($data)
$sw = [Diagnostics.Stopwatch]::StartNew(); $worst = 0
for ($i = 0; $i -lt 32; $i++) { $t = $sw.ElapsedMilliseconds; $p.WriteLine("e $b64"); $null = Get-Reply 'a '; $worst = [Math]::Max($worst, $sw.ElapsedMilliseconds - $t) }
Write-Output ("USB 16 KB round trip: {0} ms total, worst chunk {1} ms" -f $sw.ElapsedMilliseconds, $worst)
$p.WriteLine("stats"); Write-Output (Get-Reply '{"t":"stats"')
$p.Close()
