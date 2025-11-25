#include <iostream>
#include <filesystem>
#include <string>
#include <map>
#include <vector>

namespace fs = std::filesystem;

class FileOrganizer {
private:
    std::map<std::string, std::string> rules;

public:
    FileOrganizer() {
        rules[".jpg"] = "Imagenes";
        rules[".png"] = "Imagenes";
        rules[".gif"] = "Imagenes";
        rules[".mp4"] = "Videos";
        rules[".mkv"] = "Videos";
        rules[".pdf"] = "Documentos";
        rules[".docx"] = "Documentos";
        rules[".txt"] = "Documentos";
        rules[".mp3"] = "Audio";
        rules[".zip"] = "Comprimidos";
        rules[".exe"] = "Instaladores";
        rules[".msi"] = "Instaladores";
    }

    void organizeDirectory(const std::string& pathStr) {
        fs::path directoryPath(pathStr);

        if (!validatePath(directoryPath)) return;

        std::cout << "\n[+] Starting at: " << pathStr << "...\n";
        int movedCount = 0;

        try {
            for (const auto& entry : fs::directory_iterator(directoryPath)) {
                if (entry.is_regular_file() && !fs::is_symlink(entry)) {
                    processFile(entry.path(), directoryPath);
                    movedCount++;
                }
            }
        } catch (const fs::filesystem_error& e) {
            std::cerr << "Critical error in file system" << e.what() << std::endl;
        }

        std::cout << "--> " << movedCount << " Has been processed.\n";
    }

    void cleanBrokenLinks(const std::string& pathStr) {
        fs::path directoryPath(pathStr);

        if (!validatePath(directoryPath)) return;

        std::cout << "\n[+] Looking for broken symlinks in: " << pathStr << "...\n";
        int deletedCount = 0;

        for (const auto& entry : fs::directory_iterator(directoryPath)) {
            // Solo nos interesan los Symlinks
            if (fs::is_symlink(entry)) {
                // Si el enlace apunta a algo que NO existe
                if (!fs::exists(entry.path())) {
                    std::cout << " broken symlink found at: " << entry.path().filename() << std::endl;
                    try {
                        fs::remove(entry.path());
                        deletedCount++;
                    } catch (const std::exception& e) {
                        std::cerr << "Error: " << e.what() << std::endl;
                    }
                }
            }
        }
        std::cout << "--> Cleaning finished. " << deletedCount << " symlinks.\n";
    }

private:
    bool validatePath(const fs::path& p) {
        if (!fs::exists(p)) {
            std::cerr << "Error: path does not exist.\n";
            return false;
        }
        if (!fs::is_directory(p)) {
            std::cerr << "Error: path is not a folder.\n";
            return false;
        }
        return true;
    }

    void processFile(const fs::path& filePath, const fs::path& rootDir) {
        std::string extension = filePath.extension().string();

        for (auto & c: extension) c = tolower(c);

        if (rules.find(extension) != rules.end()) {
            std::string category = rules[extension];

            fs::path targetDir = rootDir / category;
            fs::path targetFile = targetDir / filePath.filename();
            fs::path linkPath = filePath;

            try {
   
                if (!fs::exists(targetDir)) {
                    fs::create_directories(targetDir);
                }
                if (fs::exists(targetFile)) {
                     std::cout << " File:  " << filePath.filename() << " (Skipped)\n";
                     return;
                }
                
                fs::rename(filePath, targetFile);
                fs::create_symlink(targetFile, linkPath);

                std::cout << " -> : " << filePath.filename() << " [" << category << "]\n";

            } catch (const fs::filesystem_error& e) {
                std::cerr << "Error " << filePath.filename() << ": " << e.what() << std::endl;
            }
        }
    }
};

int main() {
    FileOrganizer organizer;
    std::string path;
    int option = 0;

    std::cout << "========================================\n";
    std::cout << "              FileOrganizer  \n";
    std::cout << "========================================\n";
    
    std::cout << "Path: ";
    std::getline(std::cin, path);

    std::cout << "\nSelecciona una opcion:\n";
    std::cout << "1. Sort files\n";
    std::cout << "2. Clean up broken symlinks\n";
    std::cout << "option: ";
    std::cin >> option;

    if (option == 1) {
        organizer.organizeDirectory(path);
    } else if (option == 2) {
        organizer.cleanBrokenLinks(path);
    } else {
        std::cout << "Error. Select a valid option.\n";
    }

    std::cout << "Press enter to exit...";
    std::cin.ignore();
    std::cin.get();

    return 0;
}