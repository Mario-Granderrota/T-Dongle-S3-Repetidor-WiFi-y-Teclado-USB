# Prueba local no privilegiada, sin cambios de rutas/firewall y sin claves.
# Cerrar primero TDongle.pb/EXE: el firmware solo admite una sesion por interfaz.
param(
  [Parameter(Mandatory=$true)]
  [string]$Destino,
  [Parameter(Mandatory=$true)]
  [string]$Origen
)
$ErrorActionPreference = 'Stop'
$local = [System.Net.IPAddress]::Parse($Origen)
$remoto = [System.Net.IPAddress]::Parse($Destino)
if ($local.AddressFamily -ne 'InterNetwork' -or $remoto.AddressFamily -ne 'InterNetwork') { throw 'Usa direcciones IPv4.' }
function Privada([System.Net.IPAddress]$ip) {
  $b=$ip.GetAddressBytes()
  return ($b[0] -eq 10 -or ($b[0] -eq 172 -and $b[1] -ge 16 -and $b[1] -le 31) -or ($b[0] -eq 192 -and $b[1] -eq 168) -or ($b[0] -eq 169 -and $b[1] -eq 254) -or ($b[0] -eq 100 -and $b[1] -ge 64 -and $b[1] -le 127))
}
if (-not (Privada $local) -or -not (Privada $remoto)) { throw 'Solo direcciones IPv4 privadas/locales.' }
Write-Output "Destino T-Dongle: $Destino; origen fijado del PC: $Origen"
Write-Output '--- Ruta que Windows seleccionaria sin fijar origen ---'
try { Find-NetRoute -RemoteIPAddress $Destino | Format-List IPAddress,InterfaceAlias,InterfaceIndex,DestinationPrefix,NextHop,RouteMetric | Out-String | Write-Output } catch { Write-Output $_.Exception.Message }
Write-Output '--- IPv4 elegida: debe pertenecer al adaptador Wi-Fi/Ethernet ---'
try { Get-NetIPAddress -AddressFamily IPv4 -IPAddress $Origen | Format-List IPAddress,InterfaceAlias,InterfaceIndex,PrefixLength,AddressState | Out-String | Write-Output } catch { Write-Output $_.Exception.Message }
Write-Output '--- UDP 41730: consulta unicast TD8, no broadcast ---'
$udp=$null
try {
  $udp=[System.Net.Sockets.UdpClient]::new([System.Net.IPEndPoint]::new($local,0))
  $udp.Client.ReceiveTimeout=2500
  $nonce=[Guid]::NewGuid().ToString('N').ToUpperInvariant()
  $datos=[Text.Encoding]::ASCII.GetBytes("TD8 BUSCAR $nonce")
  [void]$udp.Send($datos,$datos.Length,[System.Net.IPEndPoint]::new($remoto,41730))
  $emisor=[System.Net.IPEndPoint]::new([System.Net.IPAddress]::Any,0)
  $respuesta=[Text.Encoding]::ASCII.GetString($udp.Receive([ref]$emisor))
  if ($emisor.Address.Equals($remoto) -and $respuesta.StartsWith("TD8 AQUI $nonce ")) {
    Write-Output "UDP correcto: $emisor; respuesta TD8 con nonce correcto."
  } else { Write-Output "UDP: respuesta inesperada desde $emisor." }
} catch { Write-Output "UDP fallo: $($_.Exception.GetBaseException().Message)" }
finally { if ($null -ne $udp) { $udp.Close() } }
Write-Output '--- TCP 41731: enlace fijado y saludo TD1 HOLA ---'
$tcp=$null; $espera=$null; $conectado=$false
try {
  $tcp=[System.Net.Sockets.TcpClient]::new([System.Net.IPEndPoint]::new($local,0))
  $async=$tcp.BeginConnect($remoto,41731,$null,$null)
  $espera=$async.AsyncWaitHandle
  if (-not $espera.WaitOne(3500)) { throw 'TCP sin respuesta en 3500 ms.' }
  $tcp.EndConnect($async); $conectado=$true
  Write-Output "TCP conectado: $($tcp.Client.LocalEndPoint) -> $($tcp.Client.RemoteEndPoint)"
  $stream=$tcp.GetStream(); $stream.ReadTimeout=3500; $stream.WriteTimeout=3500
  $datos=[Text.Encoding]::ASCII.GetBytes("TD1 1 HOLA`n")
  $stream.Write($datos,0,$datos.Length)
  $sb=New-Object Text.StringBuilder
  for ($i=0; $i -lt 512; $i++) {
    $b=$stream.ReadByte()
    if ($b -lt 0) { throw 'El servidor cerro TCP antes de responder HOLA.' }
    if ($b -eq 10) { break }
    [void]$sb.Append([char]$b)
  }
  $linea=$sb.ToString().Trim()
  if ($i -lt 512 -and $linea -match '^TD1 1 OK .*\bFW=([^ ]+)') { Write-Output "HOLA correcto: firmware $($Matches[1]). No se ha autenticado ni ejecutado ninguna orden." }
  else { Write-Output 'TCP accesible, pero respuesta HOLA no reconocida.' }
} catch {
  if ($conectado) { Write-Output "HOLA fallo: $($_.Exception.GetBaseException().Message)" }
  else { Write-Output "TCP fallo: $($_.Exception.GetBaseException().Message)" }
} finally { if ($null -ne $tcp) { $tcp.Close() }; if ($null -ne $espera) { $espera.Close() } }
