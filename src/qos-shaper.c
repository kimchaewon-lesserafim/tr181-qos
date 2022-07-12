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
#include <debug/sahtrace.h>

#include <qos.h>
#include "qos-shaper.h"
#include "qos-assert.h"
#include "qos-module-mngr.h"
#include "qos-node.h"

#define ME "shaper"

static inline const char* qos_get_shaper_ctrl(const qos_shaper_t* const shaper) {
    if(!shaper) {
        return NULL;
    }
    return amxc_var_constcast(cstring_t, amxd_object_get_param_value(shaper->dm_object, CONTROLLER));
}

int qos_shaper_init(qos_shaper_t* const shaper, amxd_object_t* const shaper_instance) {
    int retval = -1;

    when_null(shaper, exit);
    when_null(shaper_instance, exit);
    memset(shaper, 0, sizeof(qos_shaper_t));
    shaper_instance->priv = (void*) shaper;
    shaper->dm_object = shaper_instance;

    retval = 0;

exit:
    return retval;
}

//! [snippet trans shaper]
static amxc_var_t* qos_build_shaper_data_struct(const qos_shaper_t* const shaper) {
    amxc_var_t* var = NULL;
    qos_node_t* node = NULL;

    when_null(shaper, exit);
    var = qos_module_build_named_variant("shaper", shaper->dm_object);

    //only one scheduler can be child or parent from a shaper
    node = qos_node_find_parent_by_type(shaper->node, QOS_NODE_TYPE_SCHEDULER);
    if(!node) {
        node = qos_node_find_child_by_type(shaper->node, QOS_NODE_TYPE_SCHEDULER);
    }

    when_null(node, exit);
    var = qos_module_build_named_variant_append("scheduler", node->data.scheduler->dm_object, var);

exit:
    return var;
}
//! [snippet trans shaper]

int qos_shaper_activate(const qos_shaper_t* const shaper) {
    int retval = -1;
    amxc_var_t* data = NULL;
    amxc_var_t ret;
    const char* shaper_ctrl = NULL;

    when_null(shaper, exit);
    when_failed(amxc_var_init(&ret), exit);

    shaper_ctrl = qos_get_shaper_ctrl(shaper);
    data = qos_build_shaper_data_struct(shaper);

    retval = amxm_execute_function(shaper_ctrl, MOD_QOS_CTRL, "activate-shaper", data, &ret);

    if(retval == 0) {
        qos_shaper_dm_set_status(shaper, QOS_STATUS_ENABLED);
    } else {
        if(retval == -1) {
            qos_shaper_dm_set_status(shaper, QOS_STATUS_ERROR);
        } else {
            qos_shaper_dm_set_status(shaper, QOS_STATUS_ERROR_MISCONFIGURED);
        }
    }

    amxc_var_clean(&ret);
    amxc_var_delete(&data);
    retval = 0;

exit:
    return retval;
}

int qos_shaper_deactivate(const qos_shaper_t* const shaper) {
    int retval = -1;
    amxc_var_t* data = NULL;
    amxc_var_t ret;
    const char* shaper_ctrl = NULL;

    when_null(shaper, exit);
    when_failed(amxc_var_init(&ret), exit);

    shaper_ctrl = qos_get_shaper_ctrl(shaper);
    data = qos_build_shaper_data_struct(shaper);

    retval = amxm_execute_function(shaper_ctrl, MOD_QOS_CTRL, "deactivate-shaper", data, &ret);

    if(retval == 0) {
        qos_shaper_dm_set_status(shaper, QOS_STATUS_DISABLED);
    } else {
        if(retval == -1) {
            qos_shaper_dm_set_status(shaper, QOS_STATUS_ERROR);
        } else {
            qos_shaper_dm_set_status(shaper, QOS_STATUS_ERROR_MISCONFIGURED);
        }
    }

    amxc_var_clean(&ret);
    amxc_var_delete(&data);
    retval = 0;

exit:
    return retval;
}

int qos_shaper_new(qos_shaper_t** shaper, amxd_object_t* shaper_instance) {
    int retval = -1;
    when_null(shaper, exit);
    when_null(shaper_instance, exit);
    when_not_null(*shaper, exit);
    when_not_null((qos_shaper_t*) shaper_instance->priv, exit);

    *shaper = (qos_shaper_t*) calloc(1, sizeof(qos_shaper_t));
    when_null(*shaper, exit);

    retval = qos_shaper_init(*shaper, shaper_instance);
    when_failed(retval, failed);

exit:
    return retval;

failed:
    qos_shaper_delete(shaper);
    return retval;
}

int qos_shaper_deinit(qos_shaper_t* const shaper) {
    int retval = -1;

    when_null(shaper, exit);

    if(shaper->dm_object) {
        qos_node_t* node = (qos_node_t*) shaper->node;
        if(node && node->dm_object) {
            node->data.shaper = NULL;
        }
        shaper->dm_object->priv = NULL;
        shaper->dm_object = NULL;
    }

    retval = 0;

exit:
    return retval;
}

int qos_shaper_delete(qos_shaper_t** shaper) {
    int retval = -1;

    when_null(shaper, exit);
    when_null(*shaper, exit);

    qos_shaper_deinit(*shaper);

    free(*shaper);
    *shaper = NULL;
    retval = 0;

exit:
    return retval;
}

amxd_object_t* qos_shaper_get_dm_object(const qos_shaper_t* const shaper) {
    amxd_object_t* object = NULL;

    when_null(shaper, exit);
    object = shaper->dm_object;

exit:
    return object;
}

qos_status_t qos_shaper_dm_get_status(const qos_shaper_t* const shaper) {
    qos_status_t status = QOS_STATUS_DISABLED;
    char* str_status = NULL;

    when_null(shaper, exit);

    str_status = amxd_object_get_value(cstring_t, shaper->dm_object, "Status", NULL);
    when_str_empty(str_status, exit);

    status = qos_status_from_string(str_status);
    free(str_status);

exit:
    return status;
}

int qos_shaper_dm_set_status(const qos_shaper_t* const shaper, const qos_status_t status) {
    int retval = -1;
    const char* str_status = NULL;
    amxd_object_t* object = NULL;
    const char* param = "Status";
    amxd_status_t amx_status = amxd_status_ok;

    if(QOS_STATUS_LAST <= status) {
        goto exit;
    }

    when_null(shaper, exit);
    object = qos_shaper_get_dm_object(shaper);
    when_null(object, exit);

    str_status = qos_status_to_string(status);
    amx_status = amxd_object_set_value(cstring_t, object, param, str_status);
    when_failed(amx_status, exit);

    retval = 0;

exit:
    return retval;
}

