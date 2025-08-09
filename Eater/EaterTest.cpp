#include <iostream>
#include <string>
#include <type_traits>
#include <sstream>

// Helper trait to detect if T supports operator+
template <typename T, typename = void>
struct is_addable : std::false_type {};

template <typename T>
struct is_addable<T, decltype(void(std::declval<T>() + std::declval<T>()))> : std::true_type {};

template <typename T>
class EaterOf {
private:
    T sum;

public:
    EaterOf() : sum{} {}

    class NotEdibleException : public std::exception {
    private:
        std::string message;
    public:
        NotEdibleException(const std::string& typeName) {
            std::ostringstream oss;
            oss << "Burp! \n" << "I can't eat type: " << typeName;
            message = oss.str();
        }
        const char* what() const noexcept override {
            return message.c_str();
        }
    };

    void eat(const T& food) {
        if constexpr (is_addable<T>::value) {
            std::cout << "nom-nom\n";
            sum = sum + food;
        }
        else {
            try {
                throw NotEdibleException(typeid(T).name());
            }
            catch (const NotEdibleException& e) {
                std::cout << e.what() << std::endl;
            }
        }
    }

    T burp() const {
        return sum;
    }
};

int main() {
    EaterOf<int> intEater;
    EaterOf<double> doubleEater;
    EaterOf<std::string> stringEater;

    intEater.eat(42);
    doubleEater.eat(42.5);
    stringEater.eat("42");

    std::cout << "Int burp: " << intEater.burp() << std::endl;
    std::cout << "Double burp: " << doubleEater.burp() << std::endl;
    std::cout << "String burp: " << stringEater.burp() << std::endl;

    // Bonus: Try to eat a non-edible type
    struct Mystery {};
    EaterOf<Mystery> mysteryEater;
    mysteryEater.eat(Mystery{});

    return 0;
}

