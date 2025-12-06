#include "common.h"

// 生成带时间戳的日志文件名
std::string generate_log_filename()
{
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm local_time;

    localtime_s(&local_time, &now_time);

    // 格式化文件名: YYYYMMDD_HHMMSS.log
    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "%Y%m%d_%H%M%S", &local_time);
    return std::string(buffer) + ".log";
}

std::string generate_report_filename()
{
    auto now = std::chrono::system_clock::now();
    std::time_t now_time = std::chrono::system_clock::to_time_t(now);
    std::tm local_time;

    localtime_s(&local_time, &now_time);

    // 格式化文件名: YYYYMMDD_HHMMSS.log
    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "%Y%m%d_%H%M%S", &local_time);
    return std::string(buffer) + "_TestResult.txt";
}

// 获取连接设备的UDID列表
std::vector<std::string> getDeviceUdids()
{
    std::vector<std::string> udids;
    std::string command = "hdc list targets";
    FILE* pipe = popen(command.c_str(), "r");
    if (!pipe) {
        std::cerr << "Failed to run hdc command" << std::endl;
        return udids;
    }

    char buffer[128];
    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        std::string udid = buffer;
        udid.erase(udid.find_last_not_of(" \n\r\t") + 1);
        if (!udid.empty()) {
            std::cout << "[Debug] Found device UDID: " << udid << std::endl;
            udids.push_back(udid);
        }
    }

    pclose(pipe);
    return udids;
}

// 设置端口转发
void SetHDCForwardPortTrans(const std::string& udid, const std::string& port1, const std::string& port2)
{
    std::string command = "hdc -t " + udid + " fport tcp:" + port1 + " tcp:" + port2;
    int result = system(command.c_str());
    if (result == 0) {
        std::cout << "[Debug] Successfully set forward port forwarding for UDID: " << udid << std::endl;
    } else {
        std::cerr << "[Error] Failed to set forward port forwarding for UDID: " << udid << std::endl;
    }
}

void SetHDCReversePortTrans(const std::string& udid, const std::string& port1, const std::string& port2)
{
    std::string command = "hdc -t " + udid + " rport tcp:" + port1 + " tcp:" + port2;
    int result = system(command.c_str());
    if (result == 0) {
        std::cout << "[Debug] Successfully set reverse port forwarding for UDID: " << udid << std::endl;
    } else {
        std::cerr << "[Error] Failed to set reverse port forwarding for UDID: " << udid << std::endl;
    }
}

void SetScreenUnlock(const std::string& udid)
{
    std::string command = "hdc -t " + udid + " shell power-shell suspend";
    system(command.c_str());
    command = "hdc -t " + udid + " shell power-shell wakeup";
    system(command.c_str());
    command = "hdc -t " + udid + " shell uinput -T -m 100 1000 100 200 500";
    system(command.c_str());
    command = "hdc -t " + udid + " shell power-shell setmode 602";
    system(command.c_str());
    command = "hdc -t " + udid + " shell power-shell timeout -o 86400000";
    system(command.c_str());
}

std::string exec(const char* cmd) {
    std::array<char, 128> buffer;
    std::string result;
    std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd, "r"), pclose);
    if (!pipe) {
        throw std::runtime_error("popen() failed!");
    }
    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
        result += buffer.data();
    }
    return result;
}

int32_t GetTotalMemoryUsed(const std::string& udid)
{
    // 执行ps命令获取进程ID
    char buffer[128];
    std::string psOutput;
    FILE* psPipe = popen(("hdc -t " + udid + " shell ps -A | grep device_manager").c_str(), "r");
    if (!psPipe) {
        std::cerr << "命令执行失败: ps -A | grep device_manager" << std::endl;
        return -1;
    }
    while (fgets(buffer, sizeof(buffer), psPipe) != nullptr) {
        psOutput += buffer;
    }
    pclose(psPipe);

    // 提取进程ID
    int pid = -1;
    std::sscanf(psOutput.c_str(), "%d", &pid);
    if (pid <= 0) {
        std::cerr << "未找到进程ID" << std::endl;
        return -1;
    }
    std::cout << "获取到进程ID: " << pid << std::endl;

    // 执行hidumper命令获取内存信息
    std::string hidumperOutput;
    FILE* hidumperPipe = popen(("hdc -t " + udid + " shell hidumper --mem " + std::to_string(pid)).c_str(), "r");
    if (!hidumperPipe) {
        std::cerr << "命令执行失败: hidumper --mem " << pid << std::endl;
        return -1;
    }
    while (fgets(buffer, sizeof(buffer), hidumperPipe) != nullptr) {
        hidumperOutput += buffer;
    }
    pclose(hidumperPipe);

    // 使用正则表达式提取Total值
    std::regex pattern(R"(Total\s+(\d+))");
    std::smatch match;
    if (std::regex_search(hidumperOutput, match, pattern)) {
        int32_t totalMemory = std::stoi(match[1]);
        std::cout << "Total内存值: " << totalMemory << " kB" << std::endl;
        return totalMemory;
    } else {
        std::cerr << "未找到Total内存值" << std::endl;
        return -1;
    }
}

std::string GetTrueUdid(const std::string& uuid)
{
    // 构建HDC命令
    std::string cmd = "hdc -t " + uuid + " shell bm get -u";
    
    try {
        // 执行命令并获取输出
        std::string output = exec(cmd.c_str());
        
        // 解析输出，提取UDID
        // 示例输出格式: "udid of current device is :\n12E496E5718F2C86417827F8DD3E32D27799F92776C2B40D77264BCD12923534"
        size_t pos = output.find("udid of current device is :");
        if (pos != std::string::npos) {
            // 提取UDID行（通常在冒号后的下一行）
            pos = output.find('\n', pos);
            if (pos != std::string::npos) {
                std::string udid = output.substr(pos + 1);
                // 去除首尾空白字符
                udid.erase(0, udid.find_first_not_of(" \t\n\r"));
                udid.erase(udid.find_last_not_of(" \t\n\r") + 1);
                std::cout << "[Debug] Parsed UDID: " << udid << std::endl;
                return udid;
            }
        }
        
        // 未找到有效UDID
        throw std::runtime_error("Failed to parse UDID from output");
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return "";
    }
}