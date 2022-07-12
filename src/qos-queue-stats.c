/****************************************************************************
**
** SPDX-License-Identifier: BSD-2-Clause-Patent
**
** SPDX-FileCopyrightText: Copyright (c) 2021 SoftAtHome
**
** Redistribution and use in source and binary forms, with or
** without modification, are permitted provided that the following
** conditions are met:
**
** 1. Redistributions of source code must retain the above copyright
** notice, this list of conditions and the following disclaimer.
**
** 2. Redistributions in binary form must reproduce the above
** copyright notice, this list of conditions and the following
** disclaimer in the documentation and/or other materials provided
** with the distribution.
**
** Subject to the terms and conditions of this license, each
** copyright holder and contributor hereby grants to those receiving
** rights under this license a perpetual, worldwide, non-exclusive,
** no-charge, royalty-free, irrevocable (except for failure to
** satisfy the conditions of this license) patent license to make,
** have made, use, offer to sell, sell, import, and otherwise
** transfer this software, where such license applies only to those
** patent claims, already acquired or hereafter acquired, licensable
** by such copyright holder or contributor that are necessarily
** infringed by:
**
** (a) their Contribution(s) (the licensed copyrights of copyright
** holders and non-copyrightable additions of contributors, in
** source or binary form) alone; or
**
** (b) combination of their Contribution(s) with the work of
** authorship to which such Contribution(s) was added by such
** copyright holder or contributor, if, at the time the Contribution
** is added, such addition causes such combination to be necessarily
** infringed. The patent license shall not apply to any other
** combinations which include the Contribution.
**
** Except as expressly stated above, no rights or licenses from any
** copyright holder or contributor is granted under this license,
** whether expressly, by implication, estoppel or otherwise.
**
** DISCLAIMER
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND
** CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
** INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
** MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
** DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR
** CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
** SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
** LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF
** USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
** AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
** LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
** ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
** POSSIBILITY OF SUCH DAMAGE.
**
****************************************************************************/

#include <stdlib.h>
#include <string.h>

#include "qos-queue-stats.h"
#include "qos-assert.h"
#include "qos-module-mngr.h"
#include "qos-node.h"

int qos_queue_stats_activate(const qos_queue_stats_t* const queue_stats) {
    int retval = -1;
    qos_queue_t* queue;
    amxd_object_t* queue_object;
    const char* queue_path = NULL;

    when_null(queue_stats, exit);
    queue_path = qos_queue_stats_dm_get_queue(queue_stats);

    when_null(queue_path, failed);
    queue_object = qos_get_object(queue_path);
    when_null(queue_object, failed);
    queue = queue_object->priv;
    when_null(queue, failed);

    retval = qos_queue_stats_dm_set_status(queue_stats, QOS_STATUS_ENABLED);

exit:
    return retval;

failed:
    retval = qos_queue_stats_dm_set_status(queue_stats, QOS_STATUS_ERROR);
    return retval;
}

int qos_queue_stats_deactivate(const qos_queue_stats_t* const queue_stats) {
    int retval = -1;
    retval = qos_queue_stats_dm_set_status(queue_stats, QOS_STATUS_DISABLED);
    return retval;
}
int qos_queue_stats_init(qos_queue_stats_t* const queue_stats, amxd_object_t* const queue_stats_instance) {
    int retval = -1;

    when_null(queue_stats, exit);
    when_null(queue_stats_instance, exit);
    memset(queue_stats, 0, sizeof(qos_queue_stats_t));
    queue_stats_instance->priv = (void*) queue_stats;
    queue_stats->dm_object = queue_stats_instance;

    retval = 0;

exit:
    return retval;
}

int qos_queue_stats_new(qos_queue_stats_t** queue_stats, amxd_object_t* queue_stats_instance) {
    int retval = -1;
    when_null(queue_stats, exit);
    when_null(queue_stats_instance, exit);
    when_not_null(*queue_stats, exit);
    when_not_null((qos_queue_stats_t*) queue_stats_instance->priv, exit);

    *queue_stats = (qos_queue_stats_t*) calloc(1, sizeof(qos_queue_stats_t));
    when_null(*queue_stats, exit);

    retval = qos_queue_stats_init(*queue_stats, queue_stats_instance);
    when_failed(retval, failed);

exit:
    return retval;

failed:
    qos_queue_stats_delete(queue_stats);
    return retval;
}

int qos_queue_stats_deinit(qos_queue_stats_t* const queue_stats) {
    int retval = -1;

    when_null(queue_stats, exit);

    if(queue_stats->dm_object) {
        qos_node_t* node = (qos_node_t*) queue_stats->node;
        if(node && node->dm_object) {
            node->data.queue_stats = NULL;
        }
        queue_stats->dm_object->priv = NULL;
        queue_stats->dm_object = NULL;
    }

    retval = 0;

exit:
    return retval;
}

int qos_queue_stats_delete(qos_queue_stats_t** queue_stats) {
    int retval = -1;

    when_null(queue_stats, exit);
    when_null(*queue_stats, exit);

    qos_queue_stats_deinit(*queue_stats);

    free(*queue_stats);
    *queue_stats = NULL;
    retval = 0;

exit:
    return retval;
}

amxd_object_t* qos_queue_stats_get_dm_object(const qos_queue_stats_t* const queue_stats) {
    amxd_object_t* object = NULL;

    when_null(queue_stats, exit);
    object = queue_stats->dm_object;

exit:
    return object;
}

qos_status_t qos_queue_stats_dm_get_status(const qos_queue_stats_t* const queue_stats) {
    qos_status_t status = QOS_STATUS_DISABLED;
    char* str_status = NULL;

    when_null(queue_stats, exit);

    str_status = amxd_object_get_value(cstring_t, queue_stats->dm_object, "Status", NULL);
    when_str_empty(str_status, exit);

    status = qos_status_from_string(str_status);
    free(str_status);

exit:
    return status;
}

int qos_queue_stats_dm_set_status(const qos_queue_stats_t* const queue_stats, const qos_status_t status) {
    int retval = -1;
    const char* str_status = NULL;
    amxd_object_t* object = NULL;
    const char* param = "Status";
    amxd_status_t amx_status = amxd_status_ok;
    if(QOS_STATUS_LAST <= status) {
        goto exit;
    }

    when_null(queue_stats, exit);
    object = qos_queue_stats_get_dm_object(queue_stats);
    when_null(object, exit);

    str_status = qos_status_to_string(status);
    amx_status = amxd_object_set_value(cstring_t, object, param, str_status);
    when_failed(amx_status, exit);

    retval = 0;

exit:
    return retval;
}


amxd_object_t* qos_queue_stats_asked(amxd_object_t* object) {
    const bool enable = GET_BOOL(amxd_object_get_param_value(object, "Enable"), NULL);
    amxd_param_t* status = amxd_object_get_param_def(object, "Status");
    amxd_param_t* OutputPackets = amxd_object_get_param_def(object, "OutputPackets");
    amxd_param_t* OutputBytes = amxd_object_get_param_def(object, "OutputBytes");
    amxd_param_t* DroppedPackets = amxd_object_get_param_def(object, "DroppedPackets");
    amxd_param_t* DroppedBytes = amxd_object_get_param_def(object, "DroppedBytes");
    const char* queue_path = NULL;
    qos_queue_t* queue;
    amxd_object_t* queue_object;
    amxc_var_t* data = NULL;
    amxc_var_t ret;
    const char* queue_ctrl = NULL;
    uint32_t outpackets;
    uint32_t outbytes;
    uint32_t droppedpackets;
    uint32_t droppedbytes;
    int32_t retval = -1;

    amxc_var_init(&ret);

    if(!enable) {
        goto exit;
    }
    queue_path = GET_CHAR(amxd_object_get_param_value(object, "Queue"), NULL);
    when_null(queue_path, failed);
    queue_object = qos_get_object(queue_path);
    when_null(queue_object, failed);
    queue = queue_object->priv;
    when_null(queue, failed);

    queue_ctrl = qos_queue_dm_get_queue_ctrl(queue);

    data = qos_module_build_named_variant("queue", queue->dm_object);
    retval = amxm_execute_function(queue_ctrl, MOD_QOS_CTRL, "retrieve-stats", data, &ret);
    when_failed(retval, failed);
    outpackets = GETP_UINT32(&ret, "txpackets");
    outbytes = GETP_UINT32(&ret, "txbytes");
    droppedpackets = GETP_UINT32(&ret, "droppedpackets");
    droppedbytes = GETP_UINT32(&ret, "droppedbytes");
    amxc_var_set(cstring_t, &status->value, "Enabled");
    amxc_var_set(uint32_t, &OutputPackets->value, outpackets);
    amxc_var_set(uint32_t, &OutputBytes->value, outbytes);
    amxc_var_set(uint32_t, &DroppedPackets->value, droppedpackets);
    amxc_var_set(uint32_t, &DroppedBytes->value, droppedbytes);


exit:
    amxc_var_delete(&data);
    amxc_var_clean(&ret);
    return object;

failed:
    amxc_var_set(cstring_t, &status->value, "Error");
    amxc_var_delete(&data);
    amxc_var_clean(&ret);
    return object;
}
