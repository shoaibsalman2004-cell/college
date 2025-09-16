#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#define PORT 4433

void init_openssl()
{
    SSL_load_error_strings();
    OpenSSL_add_ssl_algorithms();
}

void cleanup_openssl()
{
    EVP_cleanup();
}

SSL_CTX* create_context()
{
    const SSL_METHOD *method;
    SSL_CTX *ctx;

    method = TLS_server_method(); // TLS 1.2+ method
    ctx = SSL_CTX_new(method);
    if (!ctx) {
        perror("Unable to create SSL context");
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    return ctx;
}

void configure_context(SSL_CTX *ctx)
{
    // Set the certificate and private key for the server
    if (SSL_CTX_use_certificate_file(ctx, "server.crt", SSL_FILETYPE_PEM) <= 0) {
        perror("Unable to load certificate file");
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    if (SSL_CTX_use_PrivateKey_file(ctx, "server.key", SSL_FILETYPE_PEM) <= 0) {
        perror("Unable to load private key file");
        ERR_print_errors_fp(stderr);
        exit(EXIT_FAILURE);
    }

    // Verify the private key matches the certificate
    if (!SSL_CTX_check_private_key(ctx)) {
        perror("Private key does not match the public certificate");
        exit(EXIT_FAILURE);
    }
}

int main()
{
    WSADATA wsaData;
    int sockfd, client_sock;
    SSL_CTX *ctx;
    SSL *ssl;
    struct sockaddr_in addr;
    char buf[1024];

    init_openssl();
    ctx = create_context();
    configure_context(ctx);

    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        perror("WSAStartup failed");
        return -1;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == INVALID_SOCKET) {
        perror("Unable to create socket");
        WSACleanup();
        exit(EXIT_FAILURE);
    }

    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        perror("Unable to bind");
        closesocket(sockfd);
        WSACleanup();
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 1) == SOCKET_ERROR) {
        perror("Unable to listen");
        closesocket(sockfd);
        WSACleanup();
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    client_sock = accept(sockfd, NULL, NULL);
    if (client_sock == INVALID_SOCKET) {
        perror("Unable to accept");
        closesocket(sockfd);
        WSACleanup();
        exit(EXIT_FAILURE);
    }

    ssl = SSL_new(ctx);
    SSL_set_fd(ssl, client_sock);

    if (SSL_accept(ssl) <= 0) {
        perror("SSL accept failed");
        ERR_print_errors_fp(stderr);
    } else {
        printf("SSL connection established\n");

        // Receive data from the client
        int bytes = SSL_read(ssl, buf, sizeof(buf));
        buf[bytes] = 0;
        printf("Received: %s\n", buf);

        // Send response to the client
        SSL_write(ssl, "Hello from server!", strlen("Hello from server!"));
    }

    SSL_free(ssl);
    closesocket(client_sock);
    closesocket(sockfd);
    WSACleanup();
    SSL_CTX_free(ctx);
    cleanup_openssl();
    return 0;
}

