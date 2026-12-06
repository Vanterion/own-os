$ErrorActionPreference = "Stop"

$currentIdentity = [Security.Principal.WindowsIdentity]::GetCurrent()
$currentPrincipal = New-Object Security.Principal.WindowsPrincipal($currentIdentity)
if (-not $currentPrincipal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) {
  Write-Host "Requesting administrator permission to format the microSD..."
  $arguments = '-NoProfile -ExecutionPolicy Bypass -File "' + $PSCommandPath + '"'
  $elevated = Start-Process -FilePath "powershell.exe" -Verb RunAs -ArgumentList $arguments -Wait -PassThru
  exit $elevated.ExitCode
}

Write-Host ""
Write-Host "VANTERION OS - microSD first-install preparation" -ForegroundColor Cyan
Write-Host "This will format ONE removable drive as FAT32 and erase its files." -ForegroundColor Yellow
Write-Host ""

$drives = @(Get-CimInstance Win32_LogicalDisk -Filter "DriveType = 2" |
  Where-Object { $_.DeviceID -match "^[A-Z]:$" } |
  Sort-Object DeviceID)

if ($drives.Count -eq 0) {
  Write-Host "No removable drive detected. Insert the microSD and try again." -ForegroundColor Red
  exit 2
}

Write-Host "Detected removable drives:"
foreach ($drive in $drives) {
  $sizeGB = [math]::Round($drive.Size / 1GB, 2)
  Write-Host ("  {0}  Label='{1}'  Size={2} GB" -f $drive.DeviceID, $drive.VolumeName, $sizeGB)
}

$letter = (Read-Host "Enter ONLY the microSD drive letter (example E)").Trim().TrimEnd(":").ToUpperInvariant()
if ($letter -notmatch "^[A-Z]$") {
  Write-Host "Invalid drive letter. Nothing was formatted." -ForegroundColor Red
  exit 3
}

$selected = $drives | Where-Object { $_.DeviceID -eq ($letter + ":") } | Select-Object -First 1
if ($null -eq $selected) {
  Write-Host "That drive was not detected as a removable drive. Nothing was formatted." -ForegroundColor Red
  exit 4
}

$sizeGB = [math]::Round($selected.Size / 1GB, 2)
if ($selected.Size -lt 24GB -or $selected.Size -gt 34GB) {
  Write-Host ("Selected drive size is {0} GB; expected a 32 GB microSD. Refusing to format." -f $sizeGB) -ForegroundColor Red
  exit 5
}

Write-Host ""
Write-Host ("SELECTED: {0}  Label='{1}'  Size={2} GB" -f $selected.DeviceID, $selected.VolumeName, $sizeGB) -ForegroundColor Yellow
Write-Host "All files on this volume will be erased. The partition layout will be kept." -ForegroundColor Yellow
$confirm = Read-Host "Type ERASE $letter to continue"
if ($confirm -cne ("ERASE " + $letter)) {
  Write-Host "Cancelled. SD card was not formatted." -ForegroundColor Yellow
  exit 6
}

try {
  Format-Volume -DriveLetter $letter -FileSystem FAT32 -NewFileSystemLabel "VANTERION" -AllocationUnitSize 32768 -Force -Confirm:$false | Out-Null
  New-Item -ItemType Directory -Path ($letter + ":\VANTERION\MEDIA\IMAGES") -Force | Out-Null
  New-Item -ItemType Directory -Path ($letter + ":\VANTERION\MEDIA\VIDEOS") -Force | Out-Null

  $verify = Get-Volume -DriveLetter $letter
  if ($verify.FileSystem -ne "FAT32" -or $verify.FileSystemLabel -ne "VANTERION") {
    throw "Filesystem verification failed."
  }
  if (-not (Test-Path ($letter + ":\VANTERION\MEDIA\IMAGES")) -or
      -not (Test-Path ($letter + ":\VANTERION\MEDIA\VIDEOS"))) {
    throw "VANTERION media folder verification failed."
  }

  Write-Host ""
  Write-Host "microSD prepared successfully: FAT32 / VANTERION" -ForegroundColor Green
  exit 0
}
catch {
  Write-Host ("microSD preparation failed: " + $_.Exception.Message) -ForegroundColor Red
  exit 7
}
