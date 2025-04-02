#include "./processing.h"

template <typename T>
constexpr bool has_get_v = requires(T t, std::vector<fs::path>& v) {
    { t.get(v) };  
};

class Dir {
    class RecursiveFileIterator {
        public:
            explicit RecursiveFileIterator(const fs::path& root) {
                if (fs::exists(root) && fs::is_directory(root)) {
                    dir_stack.emplace(fs::directory_iterator(root));
                    step();
                }
            }
        
            const fs::path& operator*() const { return *current_file; }
            const fs::path* operator->() const { return &(*current_file); }
        
            RecursiveFileIterator& operator++() {
                step();
                return *this;
            }
        
            bool operator!=(const RecursiveFileIterator& other) const {
                return !dir_stack.empty();
            }
        
        private:
            std::stack<fs::directory_iterator> dir_stack;
            std::optional<fs::path> current_file;
        
            void step() {
                while (!dir_stack.empty()) {
                    auto& it = dir_stack.top();
        
                    if (it == fs::directory_iterator()) {
                        dir_stack.pop();
                        continue;
                    }
        
                    fs::directory_entry entry = *it;
                    ++it;
        
                    if (entry.is_directory()) {
                        dir_stack.emplace(fs::directory_iterator(entry.path()));
                    } else if (entry.is_regular_file()) {
                        current_file = entry.path();
                        return;
                    }
                }
        
                current_file.reset();
            }
        };

        class FileIterator {
        public:
            explicit FileIterator (const fs::path& root) {
                if (fs::exists(root) && fs::is_directory(root)) {
                    current = fs::directory_iterator(root);
                    step();
                }
            }

            const fs::path& operator*() const { return *current_file; }
            const fs::path* operator->() const { return &(*current_file); }
        
            FileIterator& operator++() {
                step();
                return *this;
            }
        
            bool operator!=(const FileIterator& other) const {
                return current != fs::directory_iterator();
            }

        private:
            fs::directory_iterator current;
            std::optional<fs::path> current_file;
        
            void step() {
                while (current != fs::directory_iterator()) {
                    auto& it = current;
        
                    fs::directory_entry entry = *it;
                    ++it;
        
                    if (entry.is_regular_file()) {
                        current_file = entry.path();
                        return;
                    }
                }
        
                current_file.reset();
            }
        };
public:
    explicit Dir(const fs::path& directory, bool recursive = false) {
        if (recursive) {
            for (auto iter = RecursiveFileIterator(directory); iter != RecursiveFileIterator(fs::path()); ++iter) {
                files.push_back(*iter);
            }
        } else {
            for (auto iter = FileIterator(directory); iter != FileIterator(fs::path()); ++iter) {
                files.push_back(*iter);
            }
        }
    }
    auto begin() const { return files.begin(); }
    auto end() const { return files.end(); }

    template <typename T>
    Dir& operator|(T&& other) {
        other.action(files, isOpen, tokens);
        return *this;
    }


private:
    std::vector<std::string> tokens;
    std::vector<fs::path> files;
    bool isOpen = false;
};