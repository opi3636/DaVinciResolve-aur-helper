#pragma once
#include <filesystem>
#include <string>

#define EXIT_ARGUMENT_ERROR 1
#define EXIT_FILE_ERROR 2
#define EXIT_ROOT_ERROR 3
#define EXIT_CURL_ERROR 4

constexpr std::string_view helpMsg=
    "Usage: dr-aur DaVinci_Resolve_XX.X_Linux.zip"
    "\n\nFor help run dr-aur -h or dr-aur --help"
    "\nDaVinci Resolve download link: https://www.blackmagicdesign.com/support/family/davinci-resolve-and-fusion"
    "\nPro Tip: You do not need to provide your real information. You can just mash your keyboard and it should work.\n";

constexpr std::string_view exitCodeMeaning=
    "------------------------"
    "\n|  Exit Codes Meaning  |"
    "\n------------------------"
    "\n4: Curl error"
    "\n3: Program ran as root"
    "\n2: File Error"
    "\n1: Argument Error"
    "\n0: No error occurred";

inline std::filesystem::path filePath;
const std::string tmpDir = std::string(getenv("HOME")) + "/.dr-aur";

void validateArgument(int argc, char* argv[]);
bool isFileValid(const std::string& fileName);
void setupTmpEnvironment();
bool askBoolean(const std::string_view& question, bool defaultValue);
void createDummyInstallFile();
void downloadFile(const std::string &url, const std::string &fileName);
void runMakepkg();
void cleanup();
