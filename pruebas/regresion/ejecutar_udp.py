import socket, subprocess, threading, sys
exe=sys.argv[1]
for modo in ('unica','ambigua'):
    with socket.socket(socket.AF_INET,socket.SOCK_DGRAM) as s:
        s.bind(('127.0.0.2',41730)); s.settimeout(4)
        p=subprocess.Popen([exe,modo],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True)
        try:
            consulta, remoto=s.recvfrom(1024)
            nonce=consulta.decode().split()[2]
            # Un nonce ajeno y una respuesta duplicada no deben afectar la selección.
            for ip, n in [('192.168.50.199','0'*32),('192.168.50.135',nonce),('192.168.73.1',nonce),('192.168.50.135',nonce)]+([('192.168.50.136',nonce)] if modo=='ambigua' else []):
                s.sendto(f'TD8 AQUI {n} FW=0 IP={ip} TCP=41731'.encode(),remoto)
            salida,_=p.communicate(timeout=6)
            print(salida,end='')
            if p.returncode: raise SystemExit(p.returncode)
        finally:
            if p.poll() is None: p.kill(); p.wait()
