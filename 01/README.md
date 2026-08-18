Sim. Um socket TCP pode se conectar a praticamente qualquer servidor que aceite TCP — inclusive servidores HTTP/HTTPS, SSH, bancos de dados etc. O ponto fundamental é: socket é o transporte; você ainda precisa falar o protocolo que o servidor espera.

No seu ADB você faz:

socket(AF_INET, SOCK_STREAM, 0);
connect(... porta 5037 ...);

e depois fala o protocolo ADB.

Para um servidor HTTP seria a mesma base:

Seu C++
   │
   │ socket TCP
   ▼
example.com:80
   │
   └── protocolo HTTP

Por exemplo, depois de conectar à porta 80, você poderia escrever diretamente no socket:

GET / HTTP/1.1\r\n
Host: example.com\r\n
Connection: close\r\n
\r\n

e ler a resposta:

HTTP/1.1 200 OK
Content-Type: text/html
Content-Length: ...

<html>...

Portanto você poderia implementar em C++ algo conceitualmente parecido com seu adb_bridge:

Lua
 │
 │ FFI
 ▼
http_bridge.so
 │
 │ socket()
 │ connect()
 ▼
servidor:80
 │
 │ HTTP
 ▼
resposta

HTTPS é diferente

Para:

http://servidor:80

TCP puro é suficiente para implementar HTTP.

Para:

https://servidor:443

continua existindo TCP, mas há TLS por cima:

HTTP
  ↓
TLS
  ↓
TCP
  ↓
IP

Então não bastaria fazer:

connect(..., 443);
write(fd, "GET ...");

Você precisaria implementar TLS ou, muito mais sensatamente, usar uma biblioteca como OpenSSL.

Isso é exatamente o conceito interessante que seu projeto ADB está te mostrando. Você não está apenas "usando sockets"; está construindo uma pequena implementação de um protocolo de aplicação sobre TCP:

ADB:       ADB protocol → TCP → localhost:5037

HTTP:      HTTP         → TCP → servidor:80

HTTPS:     HTTP → TLS   → TCP → servidor:443

SSH:       SSH          → TCP → servidor:22

Então, sim: poderíamos pegar exatamente o conhecimento adquirido no adb-bridge e fazer um pequeno cliente HTTP em C++ sem libcurl, usando socket(), connect(), write() e read(). Isso seria um ótimo próximo exemplo porque deixaria muito clara a relação entre socket, TCP e protocolo de aplicação.


Eu estou na máquina 192.168.2.44 e tenho um nginx rodando em 192.168.2.105:8899


Sim. Da máquina 192.168.2.44, você pode abrir um socket TCP diretamente para o nginx em 192.168.2.105:8899.

O fluxo é:

192.168.2.44
    │
    │ TCP
    ▼
192.168.2.105:8899
    │
    ▼
   nginx

Em C seria algo desse tipo:

#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int main(void)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in addr = {0};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8899);

    if (inet_pton(AF_INET, "192.168.2.105", &addr.sin_addr) != 1) {
        perror("inet_pton");
        close(fd);
        return 1;
    }

    if (connect(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        close(fd);
        return 1;
    }

    const char *request =
        "GET / HTTP/1.1\r\n"
        "Host: 192.168.2.105:8899\r\n"
        "Connection: close\r\n"
        "\r\n";

    write(fd, request, strlen(request));

    char buf[4096];
    ssize_t n;

    while ((n = read(fd, buf, sizeof(buf))) > 0) {
        fwrite(buf, 1, (size_t)n, stdout);
    }

    close(fd);
    return 0;
}

Compilando:

gcc -Wall -Wextra -O2 http_socket.c -o http_socket

e rodando:

./http_socket

Você deve receber algo parecido com:

HTTP/1.1 200 OK
Server: nginx
Content-Type: text/html
Content-Length: ...

<html>
...
</html>

Antes disso, você pode testar só a conectividade TCP:

nc -vz 192.168.2.105 8899

ou o HTTP:

curl -v http://192.168.2.105:8899/

O interessante é que isso é conceitualmente quase idêntico ao seu adb-bridge: muda o destino e muda o protocolo. No ADB você conecta em 127.0.0.1:5037 e fala protocolo ADB; aqui conecta em 192.168.2.105:8899 e fala HTTP.


