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
#include <stdio.h>

#include "qos.h"
#include "qos-assert.h"
#include <qosnode/qos-node.h>
#include "qos-module-mngr.h"

static inline const char* qos_get_queue_ctrl(const qos_queue_t* const queue) {
    if(!queue) {
        return NULL;
    }
    return amxc_var_constcast(cstring_t, amxd_object_get_param_value(queue->dm_object, CONTROLLER));
}

static amxc_var_t* qos_build_queue_data_struct(const qos_queue_t* const queue) {
    amxc_var_t* data = NULL;
    qos_node_t* node = NULL;

    when_null(queue, exit);

    data = qos_module_build_named_variant("queue", queue->dm_object);

    //Do we have a scheduler attached to the queue?
    node = qos_node_find_parent_by_type(queue->node, QOS_NODE_TYPE_SCHEDULER);
    if(node) {
        data = qos_module_build_named_variant_append("scheduler", node->data.scheduler->dm_object, data);
    }

    node = qos_node_find_parent_by_type(queue->node, QOS_NODE_TYPE_QUEUE);
    if(node) {
        data = qos_module_build_named_variant_append("queue_parent", node->data.queue->dm_object, data);
    }

exit:
    return data;
}

int qos_queue_activate(const qos_queue_t* const queue) {
    int retval = -1;
    amxc_var_t* data = NULL;
    amxc_var_t ret;
    const char* queue_ctrl = NULL;

    when_null(queue, exit);
    when_failed(amxc_var_init(&ret), exit);

    queue_ctrl = qos_get_queue_ctrl(queue);
    data = qos_build_queue_data_struct(queue);

    retval = amxm_execute_function(queue_ctrl, MOD_QOS_CTRL, "activate-queue", data, &ret);

    if(retval == 0) {
        qos_queue_dm_set_status(queue, QOS_NODE_STATUS_ENABLED);
    } else {
        if(retval == -1) {
            qos_queue_dm_set_status(queue, QOS_NODE_STATUS_ERROR);
        } else {
            qos_queue_dm_set_status(queue, QOS_NODE_STATUS_ERROR_MISCONFIGURED);
        }
    }

    amxc_var_clean(&ret);
    amxc_var_delete(&data);
    retval = 0;

exit:
    return retval;
}

int qos_queue_deactivate(const qos_queue_t* const queue) {
    int retval = -1;
    amxc_var_t* data = NULL;
    amxc_var_t ret;
    const char* queue_ctrl = NULL;

    when_null(queue, exit);
    when_failed(amxc_var_init(&ret), exit);

    queue_ctrl = qos_get_queue_ctrl(queue);
    data = qos_build_queue_data_struct(queue);

    retval = amxm_execute_function(queue_ctrl, MOD_QOS_CTRL, "deactivate-queue", data, &ret);

    if(retval == 0) {
        qos_queue_dm_set_status(queue, QOS_NODE_STATUS_DISABLED);
    } else {
        if(retval == -1) {
            qos_queue_dm_set_status(queue, QOS_NODE_STATUS_ERROR);
        } else {
            qos_queue_dm_set_status(queue, QOS_NODE_STATUS_ERROR_MISCONFIGURED);
        }
    }

    amxc_var_clean(&ret);
    amxc_var_delete(&data);
    retval = 0;

exit:
    return retval;
}

