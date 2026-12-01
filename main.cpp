#include <iostream>
#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <chrono>
#include <unistd.h>
#include <sys/inotify.h>
#include <cstdlib>

namespace fs = std::filesystem;

const size_t EVENT_SIZE = sizeof(struct inotify_event);
const size_t BUF_LEN = 1024 * (EVENT_SIZE + 16);

std::string getTargetCategory(const std::string& ext) {
    static const std::unordered_map<std::string, std::string> extensionMap = {
        {".jpg", "Images"}, {".jpeg", "Images"}, {".png", "Images"}, {".gif", "Images"}, {".webp", "Images"}, {".svg", "Images"},
        {".pdf", "Documents"}, {".docx", "Documents"}, {".txt", "Documents"}, {".xlsx", "Documents"}, {".csv", "Documents"}, {".md", "Documents"},
        {".zip", "Archives"}, {".tar", "Archives"}, {".gz", "Archives"}, {".rar", "Archives"}, {".7z", "Archives"},
        {".deb", "Installers"}, {".appimage", "Installers"}, {".sh", "Installers"}, {".iso", "Installers"},
        {".mp4", "Media"}, {".mkv", "Media"}, {".mp3", "Media"}, {".wav", "Media"},
        {".cpp", "Code"}, {".h", "Code"}, {".py", "Code"}, {".js", "Code"}, {".ts", "Code"}
    };

    auto it = extensionMap.find(ext);
    if (it != extensionMap.end()) {
        return it->second;
    }
    return "Other";
}

void organizeFile(const fs::path& filePath) {
    if (!fs::exists(filePath) || !fs::is_regular_file(filePath)) return;

    std::string filename = filePath.filename().string();
    // Ignore hidden files and incomplete browser downloads
    if (filename.empty() || filename[0] == '.') return;

    std::string ext = filePath.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

    if (ext == ".crdownload" || ext == ".part" || ext == ".tmp") return;

    std::string category = getTargetCategory(ext);
    fs::path targetDir = filePath.parent_path() / category;

    std::error_code ec;
    fs::create_directories(targetDir, ec);

    fs::path destination = targetDir / filename;

    // Append timestamp if file already exists
    if (fs::exists(destination)) {
        auto now = std::chrono::system_clock::now().time_since_epoch();
        auto timestamp = std::chrono::duration_cast<std::chrono::seconds>(now).count();
        std::string newName = filePath.stem().string() + "_" + std::to_string(timestamp) + ext;
        destination = targetDir / newName;
    }

    fs::rename(filePath, destination, ec);
    if (!ec) {
        std::cout << "Moved: " << filename << " -> " << category << "/\n";
    } else {
        std::cerr << "Error moving " << filename << ": " << ec.message() << "\n";
    }
}

int main() {
    const char* homeDir = std::getenv("HOME");
    if (!homeDir) {
        std::cerr << "Could not find HOME directory.\n";
        return 1;
    }

    fs::path watchDir = fs::path(homeDir) / "Downloads";
    if (!fs::exists(watchDir)) {
        std::cerr << "Watch directory does not exist: " << watchDir << "\n";
        return 1;
    }

    int fd = inotify_init();
    if (fd < 0) {
        perror("inotify_init");
        return 1;
    }

    // Watch for files finishing writing or being moved into the folder
    int wd = inotify_add_watch(fd, watchDir.c_str(), IN_CLOSE_WRITE | IN_MOVED_TO);
    if (wd < 0) {
        perror("inotify_add_watch");
        close(fd);
        return 1;
    }

    std::cout << "Watching " << watchDir << " with C++ inotify... Press Ctrl+C to stop.\n";

    char buffer[BUF_LEN];
    while (true) {
        ssize_t length = read(fd, buffer, BUF_LEN);
        if (length < 0) {
            perror("read");
            break;
        }

        ssize_t i = 0;
        while (i < length) {
            struct inotify_event* event = reinterpret_cast<struct inotify_event*>(&buffer[i]);
            if (event->len > 0 && !(event->mask & IN_ISDIR)) {
                fs::path fullPath = watchDir / event->name;
                organizeFile(fullPath);
            }
            i += EVENT_SIZE + event->len;
        }
    }

    inotify_rm_watch(fd, wd);
    close(fd);
    return 0;
}
