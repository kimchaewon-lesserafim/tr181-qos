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

#ifndef __TEST_QOS_CLASSIFICATION_DEVICE_H__
#define __TEST_QOS_CLASSIFICATION_DEVICE_H__

int test_qos_classification_device_setup(void** state);
int test_qos_classification_device_teardown(void** state);

void test_can_add_source_vendor_class_id_classification(void** state);
void test_can_add_source_vendor_class_id_classification_exclude(void** state);
void test_can_add_source_vendor_class_id_classification_mode(void** state);
void test_can_add_source_vendor_class_id_classification_v6(void** state);
void test_can_add_source_vendor_class_id_classification_v6_exclude(void** state);
void test_can_add_dest_vendor_class_id_classification(void** state);
void test_can_add_dest_vendor_class_id_classification_exclude(void** state);
void test_can_add_dest_vendor_class_id_classification_mode(void** state);
void test_can_add_dest_vendor_class_id_classification_v6(void** state);
void test_can_add_dest_vendor_class_id_classification_v6_exclude(void** state);
void test_can_add_source_user_class_id_classification(void** state);
void test_can_add_source_user_class_id_classification_exclude(void** state);
void test_can_add_dest_user_class_id_classification(void** state);
void test_can_add_dest_user_class_id_classification_exclude(void** state);
void test_can_add_multi_ip_device_based_classification(void** state);
void test_classification_src_can_stop_matching(void** state);
void test_classification_dst_can_stop_matching(void** state);
void test_device_ips_can_be_updated_src(void** state);
void test_device_ips_can_be_updated_dst(void** state);
void test_classification_multiple_devices(void** state);
void test_classification_gmap_query_error_src(void** state);
void test_classification_gmap_query_error_dst(void** state);

#endif // __TEST_QOS_CLASSIFICATION_DEVICE_H__
