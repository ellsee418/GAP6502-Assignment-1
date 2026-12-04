#pragma once
#include <SFML/Graphics/RenderWindow.hpp>
#include <stdio.h>
#include <string>
#ifdef _WIN32
    #include <filesystem>
    #include <windows.h>
    #include <stdexcept>
#endif
namespace common
{

    const sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
    const unsigned int WIN_WIDTH = (desktop.width * 0.5f);
    const unsigned int WIN_HEIGHT = (desktop.height * 0.6f);
    constexpr unsigned int FRAME_RATE = 120;// README.txt

    //https://stackoverflow.com/questions/50889647/best-way-to-get-exe-folder-path
    inline std::string GetExeDir()
    {
    #ifdef _WIN32
        char buffer[MAX_PATH];
        GetModuleFileNameA(NULL, buffer, MAX_PATH);

        std::string::size_type pos = std::string(buffer).find_last_of("\\/");

        if (pos == std::string::npos)
            throw std::runtime_error("GetExeDir not implemented on this platform.");

        return std::string(buffer).substr(0, pos);
    #else
        throw std::runtime_error("GetExeDir not implemented on this platform.");
    #endif
    }

    //https://stackoverflow.com/questions/9235679/create-a-directory-if-it-doesnt-exist
    inline void MakeFolders()
    {
#ifdef _WIN32
        namespace fs = std::filesystem;
        std::string folders[3] = { "Assets", "Score", "Log" };
        for (size_t i = 0; i < 3; ++i)
        {
            std::string dir = GetExeDir() + "/" + folders[i];
            if (!fs::is_directory(dir) || !fs::exists(dir))
            {
                printf("'%s' folder not found. Creating folder at: %s\n", folders[i].c_str(), dir.c_str());
                fs::create_directory(dir);
            }

        }
#else
        throw std::runtime_error("MakeFolders not implemented on this platform.");
#endif
    }
}
