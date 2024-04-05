/****************************************************************************
**
** Copyright (c)  2024 SoftAtHome
**
** The information and source code contained herein is the exclusive
** property of SoftAtHome and may not be disclosed, examined, or
** reproduced in whole or in part without explicit written authorization
** of the copyright owner.
**
****************************************************************************/

#ifndef __GMAP_MOCK_H__
#define __GMAP_MOCK_H__

#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <cmocka.h>

#include <gmap/gmap.h>

void gmap_mock_callback_set(gmap_query_cb_t cb);
gmap_query_cb_t gmap_mock_callback_get(void);

amxc_var_t* gmap_mock_device_params(const char* alias);
int gmap_mock_add_ip_addr(const char* alias, uint32_t ip_version, const char* ip_addr);
int gmap_mock_del_ip_addr(const char* alias, uint32_t ip_version, const char* ip_addr);
int gmap_mock_clear_ip_addrs(const char* alias, uint32_t ip_version);

void __wrap_gmap_client_init(amxb_bus_ctx_t* bus_ctx);
gmap_query_t* __wrap_gmap_query_open_ext(const char* expression, const char* name, gmap_query_cb_t fn, void* user_data);
void __wrap_gmap_query_close(gmap_query_t* query);

//int __wrap_amxm_close_all(void);

#endif // __GMAP_MOCK_H__