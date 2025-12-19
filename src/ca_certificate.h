/*
 * Copyright (c) 2018 Nordic Semiconductor ASA
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef __CA_CERTIFICATE_H__
#define __CA_CERTIFICATE_H__

#define CA_CERTIFICATE_TAG 1

<<<<<<< Updated upstream
/* GlobalSign Root CA - R1 for https://google.com */
#if defined(CONFIG_TLS_CREDENTIAL_FILENAMES)
static const unsigned char ca_certificate[] = "sert.der";
#else
static const unsigned char ca_certificate[] = {
#include "sert.der.inc"
};
#endif

#endif
=======

#if defined(CONFIG_TLS_CREDENTIAL_FILENAMES)
static const unsigned char ca_certificate[] = "certificate.der";
#else
static const unsigned char ca_certificate[] = {
#include "certificate.der.inc"
};
#endif

#endif /* __CA_CERTIFICATE_H__ */
>>>>>>> Stashed changes
