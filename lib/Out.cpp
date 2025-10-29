#include <iostream>

class Out {
    public:
        explicit Out(std::ostream& os) : os_(os) {};

        template<typename Input>
        void  operator()(const Input& input) const {
            for (auto& i : input) {
                os_ << i << '\n';
            }
        }
        
    
    private:
        std::ostream& os_;
    };