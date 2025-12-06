#include <filesystem>
#include <gtest/gtest.h>

#include "global_environment.h"

int main(int argc, char** argv)
{
    try {
        // 初始化GTest
        ::testing::InitGoogleTest(&argc, argv);

        // 运行所有测试
        int ret = RUN_ALL_TESTS();
        // 获取当前可执行文件路径作为基础目录
        std::filesystem::path exePath = std::filesystem::current_path();
        std::filesystem::path scriptPath = exePath / "generate_html_report.py";

        // 构建命令 - 使用完整路径
        // 使用 py 启动器避免路径问题
        std::string command = "py \"" + scriptPath.string() + "\" report.xml report.html";

        int result = std::system(command.c_str());

        if (result == 0) {
            std::cout << "HTML report generated: report.html" << std::endl;
        } else {
            std::cerr << "Failed to generate HTML report. Error code: " << result << std::endl;
            // 提供更多诊断信息
            std::cerr << "Command executed: " << command << std::endl;
            std::cerr << "Script exists: " << (std::filesystem::exists(scriptPath) ? "Yes" : "No") << std::endl;
        }
        return ret;
    } catch (const std::exception& e) {
        std::cerr << "Initialization failed: " << e.what() << std::endl;
        return 1;
    }
}