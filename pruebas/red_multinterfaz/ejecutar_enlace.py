import socket, subprocess, sys
ip=sys.argv[2]
with socket.socket() as tcp, socket.socket(socket.AF_INET,socket.SOCK_DGRAM) as udp:
    tcp.bind((ip,41731));tcp.listen();tcp.settimeout(8)
    udp.bind(('127.0.0.2',41730));udp.settimeout(8)
    p=subprocess.Popen([sys.argv[1],ip],stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
    try:
        c,addr=tcp.accept(); assert addr[0]==ip, addr; c.close()
        sources=set()
        for i in range(2):
            data,addr=udp.recvfrom(1024); sources.add(addr[0]); n=data.decode().split()[2];
            udp.sendto(f'TD8 AQUI {n} FW=0 IP=192.168.50.{135+i} TCP=41731'.encode(),addr)
        assert sources=={'127.0.0.1','127.0.0.3'},sources
        out=p.communicate(timeout=6)[0]; print(out.decode('utf-8','replace'));assert p.returncode==0
        print('TCP: origen recibido verificado; UDP: dos orígenes reales verificados por el servidor.')
    finally:
        if p.poll() is None: p.kill();p.wait()
