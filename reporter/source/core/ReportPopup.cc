#include <cstdint>
#include <string_view>
#include  <toml++/toml.hpp>

#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QLabel>

namespace Monoworks 
{

    void ShowReportPopup( [[maybe_unused]] const toml::table& report )
    {
        // deserialize all the report data from toml::table
        // get extra data from os (report size)
        // init qt
        // construct the window
        // - ask the user if he wants to send crash data to the studio
        // - implement function to theoretically send the data
        // - delete the data otherwise
        // show the window 

        auto defaultVal = "Unkown"; 

        const auto& applicationData = report["Application"];

        const auto crashTime = report["Crash-Time"].value_or<std::string_view>(defaultVal);
        const auto engineVersion = applicationData["Engine-Version"].value_or<std::string_view>(defaultVal);
        const auto clientVersion = applicationData["Client-Version"].value_or<std::string_view>(defaultVal);
        const auto buildBranch = applicationData["Build-Branch"].value_or<std::string_view>(defaultVal);
        const auto commit = applicationData["Build-Commit-Hash"].value_or<std::string_view>(defaultVal);
        const auto uptime = applicationData["Engine-Uptime"].value_or<int64_t>(INT64_MAX);
        const auto graphicsAPI = applicationData["Graphics-API"].value_or<std::string_view>(defaultVal);

        const auto& system = report["System"];
        const auto osName = system["Operating-System-Name"].value_or<std::string_view>(defaultVal);
        const auto osVersion = system["Operating-System-Version"].value_or<std::string_view>(defaultVal);
        const auto arch = system["CPU-Architecture"].value_or<std::string_view>(defaultVal);
        const auto gvendor = system["Graphics-Vendor"].value_or<std::string_view>(defaultVal);
        
        const auto& memory = system["Memory"];
        const auto totalMem = memory["Total"].value_or<std::string_view>(defaultVal);
        const auto usedMem = memory["Used"].value_or<std::string_view>(defaultVal);
        const auto engineMem = memory["Engine"].value_or<std::string_view>(defaultVal);

        int x = 0;
        auto* app = new QApplication(x, nullptr);

        auto* window = new QMainWindow();
        auto* content = new QWidget(window);
        auto* layout = new QVBoxLayout(content);

            auto* label = new QLabel(QStringLiteral(
            "=== Application ===\n"
            "Crash Time: %1\n"
            "Engine Version: %2\n"
            "Client Version: %3\n"
            "Build Branch: %4\n"
            "Commit: %5\n"
            "Engine Uptime: %6\n"
            "Graphics API: %7\n"
            "\n"
            "=== System ===\n"
            "Operating System: %8\n"
            "OS Version: %9\n"
            "CPU Architecture: %10\n"
            "Graphics Vendor: %11\n"
            "\n"
            "=== Memory ===\n"
            "Total: %12\n"
            "Used: %13\n"
            "Engine: %14"
        )
            .arg(QString::fromUtf8(crashTime.data(), crashTime.size()))
            .arg(QString::fromUtf8(engineVersion.data(), engineVersion.size()))
            .arg(QString::fromUtf8(clientVersion.data(), clientVersion.size()))
            .arg(QString::fromUtf8(buildBranch.data(), buildBranch.size()))
            .arg(QString::fromUtf8(commit.data(), commit.size()))
            .arg(QString::number(uptime))
            .arg(QString::fromUtf8(graphicsAPI.data(), graphicsAPI.size()))
            .arg(QString::fromUtf8(osName.data(), osName.size()))
            .arg(QString::fromUtf8(osVersion.data(), osVersion.size()))
            .arg(QString::fromUtf8(arch.data(), arch.size()))
            .arg(QString::fromUtf8(gvendor.data(), gvendor.size()))
            .arg(QString::fromUtf8(totalMem.data(), totalMem.size()))
            .arg(QString::fromUtf8(usedMem.data(), usedMem.size()))
            .arg(QString::fromUtf8(engineMem.data(), engineMem.size()))
        );

        layout->addWidget(label);

        window->setCentralWidget(content);
        window->setWindowTitle("Crash Report");
        window->resize(400, 200);
        window->show();

        app->exec();

        delete window;
        delete app;
      

    }

}