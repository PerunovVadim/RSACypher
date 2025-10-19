#include <iostream>
#include <vector>
#include <random>
#include <stdexcept>

const int P = 13;
const int Q = 11;
const int N = P * Q;

int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

int choose_e(int phi_n) {
    if (phi_n <= 3) {
        throw std::invalid_argument("φ(n) должно быть больше 3");
    }

    std::vector<int> candidates;

    for (int candidate = 3; candidate < phi_n; ++candidate) {
        if (gcd(candidate, phi_n) == 1) {
            candidates.push_back(candidate);
        }
    }

    if (candidates.empty()) {
        throw std::runtime_error("Не найдено чисел e, взаимно простых с φ(n)");
    }

    
    std::mt19937 gen(1337);
    std::uniform_int_distribution<> dis(0, candidates.size() - 1);

    return candidates[dis(gen)];
}

int power_mod(int base, int exponent, int modulus) {
    if (modulus == 1) return 0;

    long long result = 1;
    long long b = base % modulus;

    while (exponent > 0) {
        if (exponent % 2 == 1) {
            result = (result * b) % modulus;
        }
        b = (b * b) % modulus;
        exponent = exponent / 2;
    }

    return result;
}
int calculate_d(int e, int phi_n) {
    for (int d = 1; d < phi_n; d++) {
        if ((static_cast<long long>(d) * e) % phi_n == 1) {
            return d;
        }
    }
    throw std::runtime_error("Не удалось найти d");
}

int fi(int p = P, int q = Q) {
    return (p - 1) * (q - 1);
}






int main() {
    setlocale(0, "RUS");
    
    std::cout << std::endl;

    try {
        

        std::cout << "Параметры:\np = " <<P <<"\nq = " << Q <<"\nn = " << N << std::endl;

        int phi_n = fi();
        std::cout<< "Значение функции Эйлера ф(n) =" << phi_n << std::endl;

        
        int e = choose_e(phi_n); 
        std::cout << "e = " <<e << std::endl;
        std::cout << "   Проверка: НОД(" << e << ", " << phi_n << ") = " << gcd(e, phi_n) << std::endl;
        std::cout << std::endl;

        int d = calculate_d(e, phi_n);
        std::cout << "d = " << d << std::endl;

        std::cout << "Ключи:" << std::endl;
        std::cout << "   Открытый ключ: PK = (e: " << e << ", n: " << N << ")" << std::endl;
        std::cout << "   Закрытый ключ: SK = (d: " << d << ", n: " << N << ")" << std::endl;
        std::cout << std::endl;

       
        std::cout << "ШИФРОВАНИЕ" << std::endl;
        std::cout << "==================" << std::endl;

        int message;
        std::cout << "Введите сообщение : ";
        std::cin >> message;

       

        int cyphertext = power_mod(message, e, N);
        std::cout << "Шифртекст - " << cyphertext << std::endl;

        
        std::cout << "РАСШИФРОВАНИЕ" << std::endl;
        std::cout << "=====================" << std::endl;

        

        int decrypted_message = power_mod(cyphertext, d, N);
        std::cout << "Расшифрованное сообщение:" << decrypted_message << std::endl;

        
        std::cout << "==============" << std::endl;
        std::cout << "Исходное сообщение: " << message << std::endl;
        std::cout << "Зашифрованное сообщение: " << cyphertext << std::endl;
        std::cout << "Расшифрованное сообщение: " << decrypted_message << std::endl;
        std::cout << std::endl;

       

    }
    catch (const std::exception& ex) {
        std::cerr << "Ошибка: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}