#include <arpa/inet.h>
#include <err.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define MSG_CLIENT_HELLO 0;
#define MSG_SERVER_HELLO 1;
#define MSG_END_SESSION 2;
#define MSG_BASIC_MESSAGE 3;

#define bailout(s) \
    {              \
        perror(s); \
        exit(1);   \
    }

typedef struct ClientHello
{
    uint8_t mess_type;
    uint32_t big_prime_number;
    uint32_t generator;
    uint32_t secret;
} ClientHello;

typedef struct ServerHello
{
    uint8_t mess_type;
    uint32_t secret;
    uint32_t timeout;
} ServerHello;

typedef struct EncryptedMessage
{
    uint8_t mess_type;
    uint16_t mess_len;
    uint8_t[512] message;
    uint8_t[8] mac;
} EncryptedMessage;

//TODO
void get_secret(){
    gᵃ mod p = A
}

void start_connection(const char server_name[], const char port_number[]){
    int sock = 0;
    int client_secret_number = 2;
    struct hostent *hp = NULL;
    struct sockaddr_in server;
    ClientHello hello = {
        .mess_type = MSG_CLIENT_HELLO,
        .big_prime_number = 4294967291,
        .generator = 100618,
        .secret = get_secret(),
    };

    printf("Starting...\n");
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1)
        bailout("opening stream socket");

    server.sin_family = AF_INET;

    hp = gethostbyname2(server_name, AF_INET);
    if (hp == (struct hostent *)0)
    {
        errx(2, "%s: unknown host\n", aserver_name);
    }
    memcpy((char *)&server.sin_addr, (char *)hp->h_addr, hp->h_length);
    server.sin_port = htons(atoi(port_number));

    printf("Connecting...\n");
    if (connect(sock, (struct sockaddr *)&server, sizeof server) == -1)
        bailout("connecting stream socket");
    printf("Connected. Sending ClientHello message.\n");

    // while (curr != NULL)
    // {
    //     curr_small_number = htons(curr->small_value);
    //     curr_big_number = htonl(curr->big_value);
    //     curr_len = htons(curr->text_size);

    //     memcpy(data, &curr_small_number, 2);
    //     memcpy(data + 2, &curr_big_number, 4);
    //     memcpy(data + 6, &curr_len, 2);
    //     memcpy(data + 8, &curr->text, curr->text_size);
    //     total_size = 8 + curr->text_size;

    //     total_bytes_send = 0;
    //     while (total_bytes_send < total_size)
    //     {
    //         bytes_send = write(sock, (char *)data + total_bytes_send, total_size - total_bytes_send);
    //         if (bytes_send == -1)
    //         {
    //             free_space(head);
    //             close(sock);
    //             bailout("writing on stream socket");
    //         }
    //         total_bytes_send += bytes_send;
    //     }
    //     curr = curr->next_value;
    // }
}

void sent_message(){
    printf("TODO")
}

void end_connection(){
    printf("TODO")
}

int main(int argc, char *argv[])
{
    int menu_number = 0;

    int i = 0;
    ssize_t total_bytes_send = 0;
    ssize_t bytes_send = 0;
    ssize_t total_size = 0;
    
    
    uint16_t curr_small_number;
    uint32_t curr_big_number;
    uint16_t curr_len;
    char data[8 + MAX_TEXT_LEN];

    if (argc != 3)
    {
        errx(3, "Incorrect number of argument: %d\n", argc);
    }

    while(menu_number != 4){
        printf("Menu (write correct number):\n1. Start connection\n2. Sent message\n3. End connection\n4. Close program\n");
        fflush(stdout);
        menu_number = getchar();
        if (c == EOF) {
            printf("The value you entered is incorrect. Please try again.\n")
            continue;
        }

        switch (menu_number) {
            case 1:
                start_connection(argv[1], argv[2]);
                break;
            case 2:
                sent_message();
                break;
            case 3:
                end_connection();
                break;
            case 4:
                break;
            default:
                printf("The value you entered is incorrect. Please try again.\n")
                break;
        }
    }
    return 0;
}
