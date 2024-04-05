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

#include <stdlib.h>
#include <setjmp.h>
#include <stdarg.h>
#include <cmocka.h>

#include "test_qos_classification_device.h"

int main(void) {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_can_add_source_vendor_class_id_classification),
        cmocka_unit_test(test_can_add_source_vendor_class_id_classification_exclude),
        cmocka_unit_test(test_can_add_source_vendor_class_id_classification_mode),
        cmocka_unit_test(test_can_add_source_vendor_class_id_classification_v6),
        cmocka_unit_test(test_can_add_source_vendor_class_id_classification_v6_exclude),
        cmocka_unit_test(test_can_add_dest_vendor_class_id_classification),
        cmocka_unit_test(test_can_add_dest_vendor_class_id_classification_exclude),
        cmocka_unit_test(test_can_add_dest_vendor_class_id_classification_mode),
        cmocka_unit_test(test_can_add_dest_vendor_class_id_classification_v6),
        cmocka_unit_test(test_can_add_dest_vendor_class_id_classification_v6_exclude),
        cmocka_unit_test(test_can_add_source_user_class_id_classification),
        cmocka_unit_test(test_can_add_source_user_class_id_classification_exclude),
        cmocka_unit_test(test_can_add_dest_user_class_id_classification),
        cmocka_unit_test(test_can_add_dest_user_class_id_classification_exclude),
        cmocka_unit_test(test_can_add_multi_ip_device_based_classification),
        cmocka_unit_test(test_classification_src_can_stop_matching),
        cmocka_unit_test(test_classification_dst_can_stop_matching),
        cmocka_unit_test(test_device_ips_can_be_updated_src),
        cmocka_unit_test(test_device_ips_can_be_updated_dst),
        cmocka_unit_test(test_classification_multiple_devices),
        cmocka_unit_test(test_classification_gmap_query_error_src),
        cmocka_unit_test(test_classification_gmap_query_error_dst),
    };
    return cmocka_run_group_tests(tests, test_qos_classification_device_setup, test_qos_classification_device_teardown);
}
