#include <cstdint>
#include <string_view>
#include  <toml++/toml.hpp>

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
        
        const auto& memory = system["Memory"].value_or<std::string_view>(defaultVal);
        const auto totalMem = memory["Total"].value_or<std::string_view>(defaultVal);
        const auto usedMem = memory["Used"].value_or<std::string_view>(defaultVal);
        const auto engineMem = memory["Engine"].value_or<std::string_view>(defaultVal);

    }

}