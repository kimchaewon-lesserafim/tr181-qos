#include <amxc/amxc_variant.h>

#include "qos-assert.h"
#include "tr181-qos.h"
#include "qos-config.h"

const char* qos_config_get_iptables_target(const char* param) {
    const char* target = NULL;
    amxc_var_t* iptables = amxo_parser_get_config(qos_get_parser(), "iptables");

    when_null(param, exit);
    when_null(iptables, exit);
    target = GETP_CHAR(iptables, param);

exit:
    return target;
}

const char* qos_config_get_ip6tables_target(const char* param) {
    const char* target = NULL;
    amxc_var_t* ip6tables = amxo_parser_get_config(qos_get_parser(), "ip6tables");

    when_null(param, exit);
    when_null(ip6tables, exit);
    target = GETP_CHAR(ip6tables, param);

exit:
    return target;
}
