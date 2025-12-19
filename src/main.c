<<<<<<< Updated upstream
#include <../include/zephyr/net/wifi_mgmt.h>
#include <../include/zephyr/net/net_mgmt.h>
#include <../include/zephyr/net/net_if.h>
#include <stdio.h>
#include <stdlib.h>

#if !defined(__ZEPHYR__)

#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

#else

#include <zephyr/net/socket.h>
#include <zephyr/kernel.h>

#if defined(CONFIG_NET_SOCKETS_SOCKOPT_TLS)
#include <zephyr/net/tls_credentials.h>
#include "ca_certificate.h"
#endif
#endif

#define HTTP_HOST "143.244.178.238"
#define HTTP_PORT "5000"
#define HTTP_PATH "/api/data"
#define SSTRLEN(s) (sizeof(s) - 1)
#define CHECK(r) { if (r < 0) { printf("Error: %d\n", (int)r); exit(1); } }
#define REQUEST "GET " HTTP_PATH " HTTP/1.1\r\nHost: " HTTP_HOST "\r\n\r\n"
static char response[1024];

void dump_addrinfo(const struct addrinfo *ai)
{
	printf("addrinfo @%p: ai_family=%d, ai_socktype=%d, ai_protocol=%d, "
	       "sa_family=%d, sin_port=%x\n",
	       ai, ai->ai_family, ai->ai_socktype, ai->ai_protocol, ai->ai_addr->sa_family,
	       ntohs(((struct sockaddr_in *)ai->ai_addr)->sin_port));
}

void connect_to_wifi(void)
{
	struct net_if *iface = net_if_get_first_wifi();

	if (!iface) {
		printf("No WiFi interface found!\n");
		return;
	}

	const char *ssid = "P2WiFi";
	const char *psk = "artemgay";

	struct wifi_connect_req_params params = {
		.ssid = ssid,
		.ssid_length = strlen(ssid),
		.psk = psk,
		.psk_length = strlen(psk),
		.security = WIFI_SECURITY_TYPE_PSK
	    };

	int ret = net_mgmt(NET_REQUEST_WIFI_CONNECT, iface, &params, sizeof(params));
	if (ret < 0) {
		printf("Connect request failed: %d\n", ret);
	} else {
		printf("Connect request sent\n");
	}
}
=======
#include <stdio.h>
#include <stdlib.h>
#include <../include/zephyr/net/wifi_mgmt.h>
#include <../include/zephyr/net/net_mgmt.h>
#include <../include/zephyr/net/net_if.h>
#if !defined(__ZEPHYR__)
>>>>>>> Stashed changes

#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

#else

#include <zephyr/posix/netinet/in.h>
#include <zephyr/posix/sys/socket.h>
#include <zephyr/posix/arpa/inet.h>
#include <zephyr/posix/unistd.h>
#include <zephyr/posix/netdb.h>

#include <zephyr/net/socket.h>
#include <zephyr/kernel.h>

#if defined(CONFIG_NET_SOCKETS_SOCKOPT_TLS)
#include <zephyr/net/tls_credentials.h>
#include "ca_certificate.h"
#endif

#include "net_sample_common.h"

#endif

#define HTTP_HOST "143.244.178.238"
#define HTTP_PORT "5000"
#define HTTP_PATH "/api/data"
#define SSTRLEN(s) (sizeof(s) - 1)
#define CHECK(r) { if (r < 0) { printf("Error: %d\n", (int)r); exit(1); } }
#define REQUEST "GET " HTTP_PATH " HTTP/1.1\r\nHost: " HTTP_HOST "\r\n\r\n"
static char response[1024];
static char response[1024];

void dump_addrinfo(const struct addrinfo *ai)
{
	printf("addrinfo @%p: ai_family=%d, ai_socktype=%d, ai_protocol=%d, "
	       "sa_family=%d, sin_port=%x\n",
	       ai, ai->ai_family, ai->ai_socktype, ai->ai_protocol, ai->ai_addr->sa_family,
	       ntohs(((struct sockaddr_in *)ai->ai_addr)->sin_port));
}
bool is_wifi_connected = 0;
void connect_to_wifi(void)
{
	struct net_if *iface = net_if_get_first_wifi();

	if (!iface) {
		printf("No WiFi interface found!\n");
		return;
	}

	const char *ssid = "P2WiFi";
	const char *psk = "artemgay";

	struct wifi_connect_req_params params = {
		.ssid = ssid,
		.ssid_length = strlen(ssid),
		.psk = psk,
		.psk_length = strlen(psk),
		.security = WIFI_SECURITY_TYPE_PSK
	    };

	int ret = net_mgmt(NET_REQUEST_WIFI_CONNECT, iface, &params, sizeof(params));
	if (ret < 0) {
		printf("Connect request failed: %d\n", ret);
	} else {
		printf("Connect request sent\n");
		is_wifi_connected = 1;
	}
}
int main(void)
{
	static struct addrinfo hints;
	struct addrinfo *res;
	int st, sock;
	connect_to_wifi();
<<<<<<< Updated upstream
	k_sleep(K_SECONDS(5));
=======
	while(!is_wifi_connected) {
		k_msleep(100);
		// printk("Still waiting for wifi connection... (%d)\n", i);
		// i++;
	}
>>>>>>> Stashed changes
#if defined(CONFIG_NET_SOCKETS_SOCKOPT_TLS)
	tls_credential_add(CA_CERTIFICATE_TAG, TLS_CREDENTIAL_CA_CERTIFICATE,
			   ca_certificate, sizeof(ca_certificate));
#endif

<<<<<<< Updated upstream
	printf("Preparing HTTPS GET request for https://" HTTP_HOST
=======
	printf("Preparing HTTP GET request for http://" HTTP_HOST
>>>>>>> Stashed changes
	       ":" HTTP_PORT HTTP_PATH "\n");

	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	st = getaddrinfo(HTTP_HOST, HTTP_PORT, &hints, &res);
	printf("getaddrinfo status: %d\n", st);

	if (st != 0) {
		printf("Unable to resolve address, quitting\n");
		return 0;
	}

#if 0
	for (; res; res = res->ai_next) {
		dump_addrinfo(res);
	}
#endif

	dump_addrinfo(res);

<<<<<<< Updated upstream
	sock = socket(res->ai_family, res->ai_socktype, IPPROTO_TLS_1_2);
	CHECK(sock);
	printf("sock = %d\n", sock);


=======
#if defined(CONFIG_NET_SOCKETS_SOCKOPT_TLS)
	sock = socket(res->ai_family, res->ai_socktype, IPPROTO_TLS_1_2);
#else
	sock = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
#endif
	CHECK(sock);
	printf("sock = %d\n", sock);

#if defined(CONFIG_NET_SOCKETS_SOCKOPT_TLS)
>>>>>>> Stashed changes
	sec_tag_t sec_tag_opt[] = {
		CA_CERTIFICATE_TAG,
	};
	CHECK(setsockopt(sock, SOL_TLS, TLS_SEC_TAG_LIST,
			 sec_tag_opt, sizeof(sec_tag_opt)));

	CHECK(setsockopt(sock, SOL_TLS, TLS_HOSTNAME,
			 HTTP_HOST, sizeof(HTTP_HOST)))
<<<<<<< Updated upstream
	printf("Connecting to server...\n");
	CHECK(connect(sock, res->ai_addr, res->ai_addrlen));
=======
#endif

	printf("Connecting to server...\n");
	int ret_0 = connect(sock, res->ai_addr, res->ai_addrlen);
	printf("Ret code:%d\n", ret_0);
>>>>>>> Stashed changes
	printf("Connected!\r\nSending request...\n");
	CHECK(send(sock, REQUEST, SSTRLEN(REQUEST), 0));

	printf("Response:\n\n");

	while (1) {
		int len = recv(sock, response, sizeof(response) - 1, 0);

		if (len < 0) {
			printf("Error reading response\n");
			return 0;
		}

		if (len == 0) {
			break;
		}

		response[len] = 0;
		printf("%s", response);
	}

	printf("\nClose socket\n");

	(void)close(sock);
	freeaddrinfo(res);

	return 0;
}

