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

#include <stdio.h>
#include <debug/sahtrace.h>

#include "tr181-qos.h"
#include "dm_tr181-qos.h"

#define ME "event"

void _print_event(const char* const event_name,
                  const amxc_var_t* const event_data,
                  UNUSED void* const priv) {

    SAH_TRACEZ_WARNING(ME, "Event received - %s\n", event_name);
    if(event_data) {
        fflush(stdout);
        amxc_var_dump(event_data, STDOUT_FILENO);
    }
}

void _classification_added(UNUSED const char* const sig_name,
                           const amxc_var_t* const data,
                           UNUSED void* const priv) {
    amxd_dm_t* dm = qos_get_dm();
    amxd_object_t* classifications = amxd_dm_signal_get_object(dm, data);
    amxd_object_t* classification
        = amxd_object_get_instance(classifications, NULL, GET_UINT32(data, "index"));
    const char* flags = GETP_CHAR(data, "parameters.Flags");

    SAH_TRACEZ_WARNING(ME, "Classification added - index = %d - flags = [%s]",
                       GET_UINT32(data, "index"), flags);
    amxd_object_add_mib(classification, flags);
}

void _classification_flags_changed(UNUSED const char* const sig_name,
                                   const amxc_var_t* const data,
                                   UNUSED void* const priv) {
    amxd_dm_t* dm = qos_get_dm();
    amxd_object_t* classification = amxd_dm_signal_get_object(dm, data);
    const char* old_flags = GETP_CHAR(data, "parameters.Flags.from");
    const char* new_flags = GETP_CHAR(data, "parameters.Flags.to");

    SAH_TRACEZ_WARNING(ME, "Change Classification with Flags[%s->%s]", old_flags, new_flags);

    amxd_object_remove_mib(classification, old_flags);
    amxd_object_add_mib(classification, new_flags);
}

void _queue_flags_changed(UNUSED const char* const sig_name,
                          const amxc_var_t* const data,
                          UNUSED void* const priv) {
    amxd_dm_t* dm = qos_get_dm();
    amxd_object_t* queue = amxd_dm_signal_get_object(dm, data);
    const char* old_flags = GETP_CHAR(data, "parameters.Flags.from");
    const char* new_flags = GETP_CHAR(data, "parameters.Flags.to");

    SAH_TRACEZ_WARNING(ME, "Change Queue with Flags[%s->%s]", old_flags, new_flags);

    amxd_object_remove_mib(queue, old_flags);
    amxd_object_add_mib(queue, new_flags);
}
