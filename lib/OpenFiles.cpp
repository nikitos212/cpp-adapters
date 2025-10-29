#include <fstream>

class OpenFiles {
    public:
        OpenFiles() = default;
    
        template <typename Input>
        class OpenFilesWrapper {
        public:
            OpenFilesWrapper(Input input) : input_(std::move(input)) {}
    
            class Iterator {
            public:
                using UnderlyingIt = decltype(std::declval<Input>().begin());
    
                Iterator(UnderlyingIt begin, UnderlyingIt end) 
                    : current_(begin), end_(end) {
                    if (current_ != end_) {
                        openCurrentFile();
                    }
                }
    
                std::ifstream& operator*() { 
                    if (!currentStream_.is_open()) {
                        throw std::runtime_error("Attempt to dereference invalid file stream");
                    }
                    return currentStream_; 
                }
                
                Iterator& operator++() {
                    if (current_ != end_) {
                        ++current_;
                        openCurrentFile();
                    }
                    return *this;
                }
    
                bool operator!=(const Iterator& other) const {
                    return current_ != other.current_;
                }
    
            private:
                UnderlyingIt current_;
                UnderlyingIt end_;
                std::ifstream currentStream_;
    
                void openCurrentFile() {
                    while (current_ != end_) {
                        currentStream_.close();
                        currentStream_.clear();
                        currentStream_.open(*current_);
                        
                        if (currentStream_.is_open()) {
                            break;
                        }
                        ++current_;
                    }
                }
            };
    
            auto begin() const { return Iterator(input_.begin(), input_.end()); }
            auto end() const { return Iterator(input_.end(), input_.end()); }
    
            template <typename NextAdapter>
            auto operator|(NextAdapter&& next) const {
                return next(*this);
            }
    
        private:
            Input input_;
        };
    
        template <typename Input>
        auto operator()(Input&& input) const {
            return OpenFilesWrapper<std::decay_t<Input>>(std::forward<Input>(input));
        }
    };