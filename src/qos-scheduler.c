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

#include "tr181-qos.h"
#include "qos.h"

#include <qos-scheduler.h>
#include <qos-assert.h>
#include "qos-module-mngr.h"
#include "qos-node.h"

#define ME "scheduler"

static inline const char* qos_get_scheduler_ctrl(const qos_scheduler_t* const scheduler) {
    if(!scheduler) {
        return NULL;
    }
    return amxc_var_constcast(cstring_t, amxd_object_get_param_value(scheduler->dm_object, CONTROLLER));
}

amxd_object_t* qos_scheduler_get_dm_object(const qos_scheduler_t* const scheduler) {
    amxd_object_t* object = NULL;

    when_null(scheduler, exit);
    object = scheduler->dm_object;

exit:
    return object;
}

qos_status_t qos_scheduler_dm_get_status(const qos_scheduler_t* const scheduler) {
    qos_status_t status = QOS_STATUS_DISABLED;
    char* str_status = NULL;

    when_null(scheduler, exit);

    str_status = amxd_object_get_value(cstring_t, scheduler->dm_object, "Status", NULL);
    when_str_empty(str_status, exit);

    status = qos_status_from_string(str_status);
    free(str_status);

exit:
    return status;
}

qos_scheduler_algorithm_t qos_scheduler_dm_get_scheduler_algorithm(const qos_scheduler_t* const scheduler) {
    qos_scheduler_algorithm_t algo = QOS_SCHEDULER_ALGORITHM_SP;
    char* str_algo = NULL;

    when_null(scheduler, exit);

    str_algo = amxd_object_get_value(cstring_t, scheduler->dm_object, "SchedulerAlgorithm", NULL);
    when_str_empty(str_algo, exit);

    algo = qos_scheduler_algorithm_from_string(str_algo);
    free(str_algo);

exit:
    return algo;
}

int qos_scheduler_dm_set_status(const qos_scheduler_t* const scheduler, const qos_status_t status) {
    int retval = -1;
    const char* str_status = NULL;
    amxd_object_t* object = NULL;
    const char* param = "Status";
    amxd_status_t amx_status = amxd_status_ok;

    if(QOS_STATUS_LAST <= status) {
        goto exit;
    }

    when_null(scheduler, exit);
    object = qos_scheduler_get_dm_object(scheduler);
    when_null(object, exit);

    str_status = qos_status_to_string(status);
    amx_status = amxd_object_set_value(cstring_t, object, param, str_status);
    when_failed(amx_status, exit);

    retval = 0;

exit:
    return retval;
}

int qos_scheduler_dm_set_enable(const qos_scheduler_t* const scheduler,
                                const bool enable) {
    int retval = -1;
    amxd_object_t* object = NULL;
    const char* param = "Enable";
    amxd_status_t status = amxd_status_ok;

    when_null(scheduler, exit);
    object = qos_scheduler_get_dm_object(scheduler);
    when_null(object, exit);

    status = amxd_object_set_value(bool, object, param, enable);
    when_failed(status, exit);

    retval = 0;

exit:
    return retval;
}

int32_t qos_scheduler_dm_set_shaping_rate(const qos_scheduler_t* const scheduler,
                                          int32_t shaping_rate) {
    int retval = -1;
    amxd_status_t status = amxd_status_ok;

    when_null(scheduler, exit);

    if(shaping_rate < -1) {
        shaping_rate = -1;
    }

    status = amxd_object_set_value(int32_t, scheduler->dm_object, "ShapingRate", shaping_rate);
    when_failed(status, exit);

    retval = 0;

exit:
    return retval;
}

int32_t qos_scheduler_dm_set_assured_rate(const qos_scheduler_t* const scheduler,
                                          int32_t assured_rate) {
    int retval = -1;
    amxd_status_t status = amxd_status_ok;

    when_null(scheduler, exit);

    if(assured_rate < -1) {
        assured_rate = -1;
    }

    status = amxd_object_set_value(int32_t, scheduler->dm_object, "AssuredRate", assured_rate);
    when_failed(status, exit);

    retval = 0;

exit:
    return retval;
}

int qos_scheduler_init(qos_scheduler_t* const scheduler,
                       amxd_object_t* const scheduler_instance) {
    int retval = -1;

    when_null(scheduler, exit);
    when_null(scheduler_instance, exit);
    when_not_null(scheduler_instance->priv, exit);

    memset(scheduler, 0, sizeof(qos_scheduler_t));

    scheduler->dm_object = scheduler_instance;
    scheduler_instance->priv = (void*) scheduler;

    retval = 0;

exit:
    return retval;
}

int qos_scheduler_new(qos_scheduler_t** scheduler,
                      amxd_object_t* scheduler_instance) {
    int retval = -1;

    when_null(scheduler, exit);
    when_null(scheduler_instance, exit);
    when_not_null(*scheduler, exit);
    when_not_null(scheduler_instance->priv, exit);

    *scheduler = (qos_scheduler_t*) calloc(1, sizeof(qos_scheduler_t));
    when_null(*scheduler, exit);

    retval = qos_scheduler_init(*scheduler, scheduler_instance);
    when_failed(retval, failed);

exit:
    return retval;

failed:
    qos_scheduler_delete(scheduler);
    return retval;
}

int qos_scheduler_deinit(qos_scheduler_t* const scheduler) {
    int retval = -1;

    when_null(scheduler, exit);

    if(scheduler->dm_object) {
        qos_node_t* node = (qos_node_t*) scheduler->node;
        if(node && node->dm_object) {
            node->data.scheduler = NULL;
        }
        scheduler->dm_object->priv = NULL;
        scheduler->dm_object = NULL;
    }

    retval = 0;

exit:
    return retval;
}

int qos_scheduler_delete(qos_scheduler_t** scheduler) {
    int retval = -1;
    qos_scheduler_t* scheduler_ptr = NULL;

    when_null(scheduler, exit);
    when_null(*scheduler, exit);

    scheduler_ptr = *scheduler;

    retval = qos_scheduler_deinit(scheduler_ptr);
    when_failed(retval, exit);

    free(scheduler_ptr);
    *scheduler = NULL;
    retval = 0;

exit:
    return retval;
}

static amxc_var_t* qos_build_scheduler_data_struct(const qos_scheduler_t* const scheduler) {

    int retval = -1;
    amxc_var_t* var = NULL;
    amxd_object_t* queue_object;
    const char* default_queue = NULL;
    const char* queue_path = QOS_TR181_DEVICE_QOS_QUEUE_INSTANCE;
    bool append_queue_path = false;
    amxc_string_t name_path;

    when_null(scheduler, exit);
    var = qos_module_build_named_variant("scheduler", scheduler->dm_object);

    default_queue = qos_scheduler_dm_get_default_queue(scheduler);
    when_str_empty(default_queue, exit);

    append_queue_path = strncmp(default_queue, queue_path, strlen(queue_path));

    retval = amxc_string_init(&name_path, 128);
    when_failed(retval, exit);

    retval = amxc_string_appendf(&name_path, "%s%s", (append_queue_path ? queue_path : ""), default_queue);
    when_failed(retval, exit);

    queue_object = qos_get_object(amxc_string_get(&name_path, 0));
    amxc_string_clean(&name_path);
    when_null(queue_object, exit);

    qos_module_build_named_variant_append("default_queue", queue_object, var);

exit:
    return var;
}

int qos_scheduler_activate(const qos_scheduler_t* const scheduler) {
    int retval = -1;
    amxc_var_t* data = NULL;
    amxc_var_t ret;
    const char* scheduler_ctrl = NULL;

    when_null(scheduler, exit);
    when_failed(amxc_var_init(&ret), exit);

    scheduler_ctrl = qos_get_scheduler_ctrl(scheduler);
    data = qos_build_scheduler_data_struct(scheduler);

    retval = amxm_execute_function(scheduler_ctrl, MOD_QOS_CTRL, "activate-scheduler", data, &ret);

    if(retval == 0) {
        qos_scheduler_dm_set_status(scheduler, QOS_STATUS_ENABLED);
    } else {
        if(retval == -1) {
            qos_scheduler_dm_set_status(scheduler, QOS_STATUS_ERROR);
        } else {
            qos_scheduler_dm_set_status(scheduler, QOS_STATUS_ERROR_MISCONFIGURED);
        }
    }

    amxc_var_clean(&ret);
    amxc_var_delete(&data);
    retval = 0;

exit:
    return retval;
}

int qos_scheduler_deactivate(const qos_scheduler_t* const scheduler) {
    int retval = -1;
    amxc_var_t* data = NULL;
    amxc_var_t ret;
    const char* scheduler_ctrl = NULL;

    when_null(scheduler, exit);
    when_failed(amxc_var_init(&ret), exit);

    scheduler_ctrl = qos_get_scheduler_ctrl(scheduler);
    data = qos_build_scheduler_data_struct(scheduler);

    retval = amxm_execute_function(scheduler_ctrl, MOD_QOS_CTRL, "deactivate-scheduler", data, &ret);

    if(retval == 0) {
        qos_scheduler_dm_set_status(scheduler, QOS_STATUS_DISABLED);
    } else {
        if(retval == -1) {
            qos_scheduler_dm_set_status(scheduler, QOS_STATUS_ERROR);
        } else {
            qos_scheduler_dm_set_status(scheduler, QOS_STATUS_ERROR_MISCONFIGURED);
        }
    }

    amxc_var_clean(&ret);
    amxc_var_delete(&data);
    retval = 0;

exit:
    return retval;
}

const char* qos_scheduler_algorithm_to_string(const qos_scheduler_algorithm_t algo) {
    const char* str_algo[] = {
        "WFQ", "WRR", "SP"
    };

    if(algo >= QOS_SCHEDULER_ALGORITHM_LAST) {
        return "Unknown";
    }
    return str_algo[algo];
}

qos_scheduler_algorithm_t qos_scheduler_algorithm_from_string(const char* algo) {
    qos_scheduler_algorithm_t retval = QOS_SCHEDULER_ALGORITHM_SP;
    when_str_empty(algo, exit);


    for(uint32_t i = 0; i < QOS_SCHEDULER_ALGORITHM_LAST; i++) {
        const char* str_algo = qos_scheduler_algorithm_to_string((qos_scheduler_algorithm_t) i);
        if(!strncmp(algo, str_algo, strlen(str_algo))) {
            retval = (qos_scheduler_algorithm_t) i;
            break;
        }
    }
exit:
    return retval;
}
