#include <iostream>

class Write {
    public:
        explicit Write(std::ostream& os, char delimter = '\n') : os_(os), delimter_(delimter) {};

        template<typename Input>
        Input operator()(const Input& input) const {
            for (const auto& i : input) {
                os_ << i << delimter_;
            }
            return input;
        }
        
    
    private:
        std::ostream& os_;
        char delimter_;
    };