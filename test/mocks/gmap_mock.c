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

#include <amxc/amxc_macros.h>
#include <amxc/amxc.h>
#include <amxp/amxp.h>
#include <amxd/amxd_dm.h>
#include <amxd/amxd_object.h>
#include <amxd/amxd_transaction.h>
#include <amxo/amxo.h>

#include <amxut/amxut_macros.h>
#include <amxut/amxut_bus.h>
#include <amxut/amxut_dm.h>

#include "gmap_mock.h"

static gmap_query_cb_t gmap_device_cb;

static int add_ip_addr(UNUSED amxd_object_t* object, amxd_object_t* mobject, void* priv) {
    amxc_var_t* ip_list = (amxc_var_t*) priv;
    amxc_var_t* ip_entry = amxc_var_add(amxc_htable_t, ip_list, NULL);
    amxc_var_t* address = amxc_var_add_new_key(ip_entry, "Address");
    char* ip = amxd_object_get_value(cstring_t, mobject, "Address", NULL);
    amxc_var_push(cstring_t, address, ip);

    return 0;
}

void gmap_mock_callback_set(gmap_query_cb_t cb) {
    gmap_device_cb = cb;
}

gmap_query_cb_t gmap_mock_callback_get(void) {
    return gmap_device_cb;
}

amxc_var_t* gmap_mock_device_params(const char* alias) {
    amxc_var_t* retval = NULL;
    amxc_var_t* ip_addr = NULL;
    amxd_object_t* object = NULL;

    amxc_var_new(&retval);
    amxc_var_set_type(retval, AMXC_VAR_ID_HTABLE);

    object = amxd_dm_findf(amxut_bus_dm(), "Devices.Device.%s.", alias);
    assert_non_null(object);

    ip_addr = amxc_var_add_key(amxc_llist_t, retval, "IPv4Address", NULL);
    amxd_object_for_all(object, "IPv4Address.*.", add_ip_addr, ip_addr);

    ip_addr = amxc_var_add_key(amxc_llist_t, retval, "IPv6Address", NULL);
    amxd_object_for_all(object, "IPv6Address.*.", add_ip_addr, ip_addr);

    return retval;
}

int gmap_mock_add_ip_addr(const char* alias, uint32_t ip_version, const char* ip_addr) {
    int retval = -1;
    amxd_trans_t trans;

    amxd_trans_init(&trans);
    if(ip_version == 4) {
        amxd_trans_select_pathf(&trans, "Devices.Device.%s.IPv4Address", alias);
    } else {
        amxd_trans_select_pathf(&trans, "Devices.Device.%s.IPv6Address", alias);
    }
    amxd_trans_add_inst(&trans, 0, NULL);
    amxd_trans_set_value(cstring_t, &trans, "Address", ip_addr);
    retval = amxd_trans_apply(&trans, amxut_bus_dm());

    amxd_trans_clean(&trans);
    return retval;
}

int gmap_mock_del_ip_addr(const char* alias, uint32_t ip_version, const char* ip_addr) {
    int retval = -1;
    amxc_var_t ret;
    amxc_string_t object;

    amxc_var_init(&ret);
    amxc_string_init(&object, 0);

    if(ip_version == 4) {
        amxc_string_setf(&object, "Devices.Device.%s.IPv4Address.[Address == '%s'].", alias, ip_addr);
    } else {
        amxc_string_setf(&object, "Devices.Device.%s.IPv6Address.[Address == '%s'].", alias, ip_addr);
    }

    retval = amxb_del(amxut_bus_ctx(), amxc_string_get(&object, 0), 0, NULL, &ret, 5);

    amxc_string_clean(&object);
    amxc_var_clean(&ret);
    return retval;
}

int gmap_mock_clear_ip_addrs(const char* alias, uint32_t ip_version) {
    int retval = -1;
    amxc_string_t object;
    amxc_var_t ret;

    amxc_var_init(&ret);
    amxc_string_init(&object, 0);
    amxc_string_setf(&object, "Devices.Device.%s.%s.*.", alias, ip_version == 4 ? "IPv4Address" : "IPv6Address");

    retval = amxb_del(amxut_bus_ctx(), amxc_string_get(&object, 0), 0, NULL, &ret, 5);

    amxc_string_clean(&object);
    amxc_var_clean(&ret);
    return retval;
}

void __wrap_gmap_client_init(UNUSED amxb_bus_ctx_t* bus_ctx) {
    return;
}

gmap_query_t* __wrap_gmap_query_open_ext(const char* expression, UNUSED const char* name, gmap_query_cb_t fn, void* user_data) {
    gmap_query_t* query = NULL;

    check_expected(expression);

    query = (gmap_query_t*) calloc(1, sizeof(gmap_query_t));
    query->data = user_data;
    gmap_mock_callback_set(fn);

    return query;
}

void __wrap_gmap_query_close(gmap_query_t* query) {
    free(query);
}
