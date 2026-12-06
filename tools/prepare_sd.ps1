$ErrorActionPreference = "Stop"

function Stop-Safely([string]$Message, [int]$Code) {
  Write-Host $Message -ForegroundColor Red
  exit $Code
}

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
Write-Host "This formats ONE selected removable volume as FAT32 and erases its files." -ForegroundColor Yellow
Write-Host "The physical disk partition layout will not be changed."
Write-Host ""

$volumes = @(Get-CimInstance Win32_LogicalDisk -Filter "DriveType = 2" |
  Where-Object { $_.DeviceID -match "^[A-Z]:$" } |
  Sort-Object DeviceID)

if ($volumes.Count -eq 0) {
  Stop-Safely "No removable drive detected. Insert the microSD and try again." 2
}

$driveInfo = @()
foreach ($volume in $volumes) {
  $letter = $volume.DeviceID.TrimEnd(":")
  try {
    $partition = Get-Partition -DriveLetter $letter -ErrorAction Stop
    $disk = Get-Disk -Number $partition.DiskNumber -ErrorAction Stop
    $driveInfo += [pscustomobject]@{
      Letter = $letter
      Volume = $volume
      Partition = $partition
      Disk = $disk
    }
    $sizeGB = [math]::Round($volume.Size / 1GB, 2)
    $serial = if ([string]::IsNullOrWhiteSpace($disk.SerialNumber)) { "Unavailable" } else { $disk.SerialNumber.Trim() }
    Write-Host ("  {0}: Volume='{1}'  VolumeSize={2} GB  Disk={3}  Model='{4}'  Serial='{5}'  Bus={6}" -f
      $letter, $volume.VolumeName, $sizeGB, $disk.Number, $disk.FriendlyName, $serial, $disk.BusType)
  }
  catch {
    Write-Host ("  {0}: Could not safely identify its physical disk; it will not be selectable." -f $letter) -ForegroundColor Yellow
  }
}

$letter = (Read-Host "Enter ONLY the microSD drive letter (example E)").Trim().TrimEnd(":").ToUpperInvariant()
if ($letter -notmatch "^[A-Z]$") {
  Stop-Safely "Invalid drive letter. Nothing was formatted." 3
}

$selected = $driveInfo | Where-Object { $_.Letter -eq $letter } | Select-Object -First 1
if ($null -eq $selected) {
  Stop-Safely "That volume could not be mapped to a physical disk. Nothing was formatted." 4
}

$disk = Get-Disk -Number $selected.Disk.Number -ErrorAction Stop
$sizeGB = [math]::Round($selected.Volume.Size / 1GB, 2)
$diskSizeGB = [math]::Round($disk.Size / 1GB, 2)
$serial = if ([string]::IsNullOrWhiteSpace($disk.SerialNumber)) { "UNAVAILABLE" } else { $disk.SerialNumber.Trim() }
$diskIdentity = "DISK $($disk.Number) SERIAL $serial"

if ($selected.Volume.Size -lt 24GB -or $selected.Volume.Size -gt 34GB -or
    $disk.Size -lt 24GB -or $disk.Size -gt 40GB) {
  Stop-Safely ("Selected volume/disk size is outside the expected 32 GB microSD range (volume {0} GB, disk {1} GB). Refusing to format." -f $sizeGB, $diskSizeGB) 5
}
if ($disk.IsBoot -or $disk.IsSystem) {
  Stop-Safely "Selected physical disk contains a boot/system volume. Refusing to format." 5
}
if ($disk.BusType -notin @("USB", "SD", "MMC", "Unknown")) {
  Stop-Safely ("Unexpected disk bus type '{0}'. Refusing to format." -f $disk.BusType) 5
}

Write-Host ""
Write-Host ("SELECTED VOLUME: {0}:  Label='{1}'  VolumeSize={2} GB" -f $letter, $selected.Volume.VolumeName, $sizeGB) -ForegroundColor Yellow
Write-Host ("PHYSICAL DISK: {0}  Model='{1}'  Serial='{2}'  DiskSize={3} GB  Bus={4}" -f
  $disk.Number, $disk.FriendlyName, $serial, $diskSizeGB, $disk.BusType) -ForegroundColor Yellow
Write-Host "All files on this volume will be erased. The partition layout will be kept." -ForegroundColor Yellow
$confirm = Read-Host "Type ERASE $letter $diskIdentity to continue"
$expected = "ERASE $letter $diskIdentity"
if ($confirm -cne $expected) {
  Write-Host "Cancelled. SD card was not formatted." -ForegroundColor Yellow
  exit 6
}

try {
  # Re-check the volume-to-disk mapping immediately before the destructive operation.
  $currentPartition = Get-Partition -DriveLetter $letter -ErrorAction Stop
  $currentDisk = Get-Disk -Number $currentPartition.DiskNumber -ErrorAction Stop
  if ($currentDisk.Number -ne $disk.Number -or
      $currentDisk.UniqueId -ne $disk.UniqueId -or
      $currentDisk.SerialNumber -ne $disk.SerialNumber -or
      $currentDisk.IsBoot -or $currentDisk.IsSystem) {
    throw "Physical disk identity changed after confirmation. No format was started."
  }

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
