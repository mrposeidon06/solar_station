/*
 * Copyright (c) 2016 Intel Corporation.
 *
 * SPDX-License-Identifier: Apache-2.0
 */
#include <../include/zephyr/net/wifi_mgmt.h>
#include <../include/zephyr/net/net_mgmt.h>
#include <../include/zephyr/net/net_if.h>
void connect_to_wifi(void)
{
	struct net_if *iface = net_if_get_first_wifi();

	if (!iface) {
		printk("No WiFi interface found!\n");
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
		printk("Connect request failed: %d\n", ret);
	} else {
		printk("Connect request sent\n");
	}
}

int main(void)
{
	connect_to_wifi();
	return 0;
}
