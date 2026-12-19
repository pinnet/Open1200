# Plays a scale through the MIDI Bridge board from the PC, then lists incoming MIDI.
param([int]$Channel = 1)
$ErrorActionPreference = 'Stop'

$device = Get-CimInstance Win32_PnPEntity |
  Where-Object { $_.PNPDeviceID -like '*VID_CAFE&PID_4D31*' -and $_.Name -like '*(COM*)*' } |
  Select-Object -First 1
if (-not $device) {
  Write-Host 'MIDI Bridge not found. Connect its socket end to the PC, with midibridge-cm.uf2 loaded.'
  exit 1
}
$name = [regex]::Match($device.Name, 'COM\d+').Value
$port = New-Object System.IO.Ports.SerialPort $name, 31250, 'None', 8, 'One'
$port.DtrEnable = $true
$port.WriteTimeout = 2000
$on = [byte](0x90 + $Channel - 1)
$off = [byte](0x80 + $Channel - 1)

function Send([byte[]]$bytes) { $port.Write($bytes, 0, $bytes.Length) }

try {
  $port.Open()
  Write-Host "MIDI Bridge found on $name. Playing a scale on channel $Channel."
  foreach ($note in 60, 62, 64, 65, 67, 69, 71, 72) {
    Write-Host "Note $note"
    Send @($on, $note, 100)
    Start-Sleep -Milliseconds 300
    Send @($off, $note, 0)
  }
  Write-Host 'Listening for 30 seconds. Play something on the synth.'
  $line = ''
  $end = (Get-Date).AddSeconds(30)
  while ((Get-Date) -lt $end) {
    while ($port.BytesToRead -gt 0) {
      $b = $port.ReadByte()
      if ($b -ge 0xF8) { continue }   # skip clock and active sensing
      if ($b -ge 0x80 -and $line) { Write-Host $line; $line = '' }
      $line += '{0:X2} ' -f $b
    }
    Start-Sleep -Milliseconds 5
  }
  if ($line) { Write-Host $line }
  Write-Host 'Finished.'
} finally {
  if ($port.IsOpen) { $port.Close() }
}
