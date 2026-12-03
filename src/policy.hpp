#pragma once
#include "model.hpp"
#include <string_view>

namespace mpg {
struct InstalledRoot {
    std::wstring path;
    std::wstring name;
    unsigned steamAppId = 0;
    std::wstring catalogId;
    bool verifiedGame = false;
};
struct Match {
    bool matched = false;
    std::wstring name;
    std::wstring catalogId;
    bool service = false;
};
// Facts about a running process beyond its image path. Java games share the
// generic java.exe/javaw.exe image, so the launch command line identifies them.
struct ProcessHints {
    bool minecraftJava = false;  // command line is a Minecraft client launch
    bool javaHelper = false;     // command line is a launcher helper (e.g. JavaCheck)
};
enum class JavaLaunch { Unknown, MinecraftClient, Helper };
bool javaExecutable(std::wstring_view path);
// Classifies a java/javaw command line without retaining it (it can carry tokens).
JavaLaunch classifyJavaCommandLine(std::wstring_view commandLine);
std::wstring normalizePath(std::wstring_view path);
bool samePath(std::wstring_view a, std::wstring_view b);
bool pathWithin(std::wstring_view path, std::wstring_view root);
bool excludedExecutable(std::wstring_view path);
std::wstring defaultCatalogId(std::wstring_view path);
Match matchProgram(std::wstring_view path, const Settings&,
                   const std::vector<InstalledRoot>& roots = {},
                   const ProcessHints& hints = {});
bool validSettings(const Settings&);
}
