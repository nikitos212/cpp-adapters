#include "./processing.h"

class Out {
    public:
        explicit Out(std::ostream& os, char delimter) : os_(os), delimter_(delimter) {};

        void action (std::vector<fs::path>& v, bool& isOpen, std::vector<std::string>& tokens) {
            for (auto& i : tokens) {
                os_ << i << delimter_;
            }
        }
        
    
    private:
        std::ostream& os_;
        char delimter_;
    };