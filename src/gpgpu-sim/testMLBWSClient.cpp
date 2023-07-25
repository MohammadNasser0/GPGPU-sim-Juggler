#include <iostream>
#include <string>
#include <sstream>
#include "MLBWSClient.h"

int main() {
    // Usage example
    const std::string host = "172.17.0.2";
    const std::string port = "5500";

    std::stringstream js_str;
    js_str << "{\"Total_core_cache_fail_stats_breakdown_INST_ACC_R_MSHR_MERGE_ENRTY_FAIL\":" << 0
           << ",\"gpu_total_sim_rate\":" << 698796
           << ",\"Total_core_cache_stats_breakdown_INST_ACC_R_RESERVATION_FAIL\":" << 0
           << ",\"gpu_stall_icnt2sh\":" << 41831
           << ",\"distro_w31\":" << 31243
           << ",\"partiton_level_parallism_util_total\":" << 1.2911
           << ",\"L1I_total_cache_misses\":" << 2100
           << ",\"avg_mrq_latency\":" << 10
           << ",\"L1C_total_cache_miss_rate\":" << 0.0117
           << ",\"Total_core_cache_stats_breakdown_GLOBAL_ACC_R_HIT\":" << 0
           << ",\"gpu_tot_sim_insn\":" << 480772096
           << ",\"L2_total_cache_pending_hits\":" << 94103
           << "}";
    std::string data = js_str.str();
    std::string endpoint = "/predict";

    std::string response = MLBWSClient::getInstance(host, port)->sendPostRequest(data, endpoint);
    std::cout << "Response: " << response << std::endl;

    return 0;
}
