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

#if !defined(__QOS_SCHEDULER_H__)
#define __QOS_SCHEDULER_H__

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>

#include <amxc/amxc.h>
#include <amxp/amxp.h>
#include <amxd/amxd_object.h>

#define QOS_TR181_DEVICE_QOS_SCHEDULER_PATH "QoS.Scheduler"
#define QOS_TR181_DEVICE_QOS_SCHEDULER_INSTANCE "QoS.Scheduler."
#define QOS_TR181_DEVICE_QOS_SCHEDULER_OBJECT_NAME "Scheduler"

struct _qos_node;

//! [architecture scheduler struct]
typedef struct _qos_scheduler {
    amxd_object_t* dm_object; /**< The data model object */
    struct _qos_node* node;   /**< A pointer to the node object */
} qos_scheduler_t;
//! [architecture scheduler struct]

amxd_object_t* qos_scheduler_get_dm_object(const qos_scheduler_t* const scheduler);
static inline const char* qos_scheduler_dm_get_alias(const qos_scheduler_t* const scheduler) {
    return scheduler == NULL ? NULL : amxc_var_constcast(cstring_t, amxd_object_get_param_value(scheduler->dm_object, "Alias"));
}
static inline const char* qos_scheduler_dm_get_default_queue(const qos_scheduler_t* const scheduler) {
    return scheduler == NULL ? NULL : amxc_var_constcast(cstring_t, amxd_object_get_param_value(scheduler->dm_object, "DefaultQueue"));
}
static inline bool qos_scheduler_dm_get_enable(const qos_scheduler_t* const scheduler) {
    return scheduler == NULL ? false : amxd_object_get_value(bool, scheduler->dm_object, "Enable", NULL);
}
static inline int32_t qos_scheduler_dm_get_shaping_rate(const qos_scheduler_t* const scheduler) {
    return scheduler == NULL ? -1 : amxd_object_get_value(int32_t, scheduler->dm_object, "ShapingRate", NULL);
}
static inline int32_t qos_scheduler_dm_get_assured_rate(const qos_scheduler_t* const scheduler) {
    return scheduler == NULL ? -1 : amxd_object_get_value(int32_t, scheduler->dm_object, "AssuredRate", NULL);
}

int qos_scheduler_activate(const qos_scheduler_t* const scheduler);
int qos_scheduler_deactivate(const qos_scheduler_t* const scheduler);
int qos_scheduler_new(qos_scheduler_t** scheduler, amxd_object_t* const x_scheduler_instance);
int qos_scheduler_delete(qos_scheduler_t** scheduler);
int qos_scheduler_init(qos_scheduler_t* const scheduler, amxd_object_t* const x_scheduler_instance);
int qos_scheduler_deinit(qos_scheduler_t* const scheduler);

int qos_scheduler_dm_set_enable(const qos_scheduler_t* const scheduler,
                                const bool enable);
int32_t qos_scheduler_dm_set_shaping_rate(const qos_scheduler_t* const scheduler,
                                          int32_t shaping_rate);
int32_t qos_scheduler_dm_set_assured_rate(const qos_scheduler_t* const scheduler,
                                          int32_t assured_rate);

#ifdef __cplusplus
}
#endif

#endif // __QOS_SCHEDULER_H__
