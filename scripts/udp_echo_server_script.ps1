$udp = New-Object System.Net.Sockets.UdpClient
$udp.Client.ReceiveTimeout = 3000

$ip = "169.254.217.100"
$port = 50000
$message = "Hello UDP server"

$data = [System.Text.Encoding]::ASCII.GetBytes($message)

try {
    $udp.Connect($ip, $port)

    $udp.Send($data, $data.Length) | Out-Null
    Write-Host "Sent: $message"

    $remote = $null
    $response = $udp.Receive([ref]$remote)
    $reply = [System.Text.Encoding]::ASCII.GetString($response)

    Write-Host "Received: $reply" -ForegroundColor Green
    Write-Host "From: $remote"
    Write-Host "Local endpoint: $($udp.Client.LocalEndPoint)"
}
catch {
    Write-Host "Error: $_" -ForegroundColor Red
}
finally {
    $udp.Close()
}