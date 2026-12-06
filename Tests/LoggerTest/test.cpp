#include "FLogger.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>

int main() {
    const auto root = std::filesystem::temp_directory_path() /
        ("feilib-logger-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    try {
        std::filesystem::create_directories(root);
        const auto file = root / "lifecycle.log";
        for (const auto* message : {"first instance", "second instance"}) {
            {
                Fei::LoggerConfig config;
                config.saveFileName = file.string();
                config.showLvl = Fei::lvl::off;
                Fei::Logger logger(config);
                logger.log(Fei::lvl::info, "{}", message);
            }
            if (Fei::Logger::valid()) throw std::runtime_error("Logger singleton remained registered");
            {
                std::ifstream input(file);
                const std::string contents{std::istreambuf_iterator<char>(input), {}};
                if (contents.find(message) == std::string::npos)
                    throw std::runtime_error("Logger destruction did not flush the file");
            }
            if (!std::filesystem::remove(file)) throw std::runtime_error("Log file was not removed");
        }
        std::filesystem::remove(root);
        std::cout << "Logger recreation, flush and file release passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
