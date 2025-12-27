#include <print>
#include <regex>
#include <iostream>
#include <unistd.h>
#include <curl/curl.h>
#include <fstream>

#include "main.hpp"

int main(const int argc, char *argv[]) {
    if (getuid() == 0) {
        std::println("Error: This program cannot be run as root/with sudo! \n{}", helpMsg);
        std::exit(EXIT_ROOT_ERROR);
    }
    validateArgument(argc, argv);

    setupTmpEnvironment();

    createDummyInstallFile();

    downloadFile("https://aur.archlinux.org/cgit/aur.git/plain/PKGBUILD?h=davinci-resolve", "PKGBUILD");
    downloadFile("https://aur.archlinux.org/cgit/aur.git/plain/davinci-control-panels-setup.sh?h=davinci-resolve",
                 "davinci-control-panels-setup.sh");

    runMakepkg();
    cleanup();
}

void validateArgument(const int argc, char* argv[]) {
    if (argc != 2) {
        std::println("Error: Wrong number of arguments! \n{}", helpMsg);
        std::exit(EXIT_ARGUMENT_ERROR);
    }

    const std::string argument = argv[1];

    if (argument == "-h" || argument == "--help") {
        std::println(helpMsg);
        std::exit(EXIT_SUCCESS);
    }

    filePath = std::filesystem::path(argument);

if (!exists(filePath)) {
        std::println("Error: File doesnt exist. \n{}", helpMsg);
        std::exit(EXIT_FILE_ERROR);
    }

    if (!isFileValid(filePath.filename().string())) {
        std::println("Error: File provided doesnt match expected name. \n{}", helpMsg);
        std::exit(EXIT_FILE_ERROR);
    }

    
}

bool isFileValid(const std::string& fileName) {
    const std::regex pattern(R"(DaVinci_Resolve_\d{2}\.\d_Linux\.zip)");
    const std::regex pattern2(R"(DaVinci_Resolve_\d{2}\.\d.\d_Linux\.zip)");
    if (std::regex_match(fileName, pattern2) | std::regex_match(fileName, pattern)) {
        return true;
    }

    return false;
}

void setupTmpEnvironment() {
    tmpDir = std::string(getenv("HOME")) + "/.dr-aur"; 
    std::println("Setting up temporary environment...");
    std::filesystem::create_directory(tmpDir);
    std::println("Copying {} to temporary directory {}", filePath.string(), tmpDir);
    std::filesystem::copy_file(filePath, tmpDir + "/" + filePath.filename().string());

    if (askBoolean("Do wish to remove the original file?", true)) {
       std::filesystem::remove(filePath.string());
    }

    filePath = tmpDir + "/" + filePath.filename().string();
}

bool askBoolean(const std::string_view& question, const bool defaultValue) {
    std::string suffix = "[y/N]: ";
    if (defaultValue) {
        suffix = "[Y/n]: ";
    }
    while (true) {
        std::print("{} {}", question, suffix);
        std::string answer;
        std::getline(std::cin, answer);
        std::transform(answer.begin(), answer.end(), answer.begin(), toupper);
        if (answer.empty() && defaultValue) {
            return true;
        }
        if (answer.empty()) {
            return false;
        }
        if (answer == "N") {
            return false;
        }
        if (answer == "Y") {
            return true;
        }
        std::println("Invalid input!");
    }
}

void createDummyInstallFile() {
    std::println("Creating dummy file...");
    std::ofstream installFile (tmpDir + "/davinci-resolve.install");
    installFile.close();
}

void downloadFile(const std::string &url, const std::string &fileName) {
    CURL* curlHandle = curl_easy_init();
    if (!curlHandle) {
        std::println("Error: Curl initialization failed! \n{}", helpMsg);
        std::exit(EXIT_CURL_ERROR);
    }

    std::string fullPath = tmpDir + "/" + fileName;

    FILE *file = fopen(fullPath.c_str(), "wb");
    if (!file) {
        std::println("Error: Cannot open file {} for writing", fullPath);
        curl_easy_cleanup(curlHandle);
        std::exit(EXIT_FILE_ERROR);
    }

    std::println("Downloading {}...", fileName);

    curl_easy_setopt(curlHandle, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curlHandle, CURLOPT_WRITEDATA, file);
    curl_easy_setopt(curlHandle, CURLOPT_WRITEFUNCTION, NULL);

    CURLcode result = curl_easy_perform(curlHandle);

    if (result != CURLE_OK) {
        std::println("Error: Download failed: {}", curl_easy_strerror(result));
        fclose(file);
        curl_easy_cleanup(curlHandle);
        std::exit(EXIT_CURL_ERROR);
    }

    fclose(file);
    curl_easy_cleanup(curlHandle);
}

void runMakepkg() {
    std::println("Running makepkg -si...");
    const std::filesystem::path pwd = std::filesystem::current_path();
    std::filesystem::current_path(tmpDir);
    system("makepkg -si");
    std::println("setting PWD back...");
    std::filesystem::current_path(pwd);
}

void cleanup() {
    std::println("Cleaning up...");
    std::filesystem::remove_all(tmpDir);
    std::println("Done!");
}
