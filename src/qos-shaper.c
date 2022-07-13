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

#include "qos.h"
#include <qosnode/qos-shaper.h>
#include "qos-assert.h"
#include "qos-module-mngr.h"
#include <qosnode/qos-node.h>

static inline const char* qos_get_shaper_ctrl(const qos_shaper_t* const shaper) {
    if(!shaper) {
        return NULL;
    }
    return amxc_var_constcast(cstring_t, amxd_object_get_param_value(shaper->dm_object, CONTROLLER));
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
        qos_shaper_dm_set_status(shaper, QOS_NODE_STATUS_ENABLED);
    } else {
        if(retval == -1) {
            qos_shaper_dm_set_status(shaper, QOS_NODE_STATUS_ERROR);
        } else {
            qos_shaper_dm_set_status(shaper, QOS_NODE_STATUS_ERROR_MISCONFIGURED);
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
        qos_shaper_dm_set_status(shaper, QOS_NODE_STATUS_DISABLED);
    } else {
        if(retval == -1) {
            qos_shaper_dm_set_status(shaper, QOS_NODE_STATUS_ERROR);
        } else {
            qos_shaper_dm_set_status(shaper, QOS_NODE_STATUS_ERROR_MISCONFIGURED);
        }
    }

    amxc_var_clean(&ret);
    amxc_var_delete(&data);
    retval = 0;

exit:
    return retval;
}

