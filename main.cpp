#include <iostream>
#include <iomanip>
#include <chrono>
#include <string>
#include "BigInt.h"

void printCheck(const std::string& name, bool ok) {
    std::cout << name << ": " << (ok ? "УСПІШНО" : "ПОМИЛКА") << std::endl;
}

void runLab2DemoAndTests() {
    BigInt a("0x8D4F19A23C70E5B691A824D05E6B3F17C04982DA71F36B942A5C08E169D473B7");
    BigInt b("0xB72E94C1058A3D6FE419C7026F3B85A91D904E7CA265F13848C179B09E3D6257");
    BigInt c("0x49C17E05D83A6B921F50E48C72B93A61E6048D1F3A7C259095E1B4680C83F72D");
    BigInt n("0xF3A891C47E205D9B4C16B83F90D4E27A6B581F0C2E97A4D183C605BED7419A2B");

    std::cout << "=== Вхідні тестові числа (HEX) ===" << std::endl;
    std::cout << "a = "; a.printHex();
    std::cout << "b = "; b.printHex();
    std::cout << "c = "; c.printHex();
    std::cout << "n = "; n.printHex();

    std::cout << "\n=== Результати операцій (HEX) ===" << std::endl;
    BigInt g = BigInt::gcd(a, b);
    BigInt l = BigInt::lcm(a, b);
    BigInt addRes = BigInt::modAdd(a, b, n);
    BigInt subRes = BigInt::modSub(a, b, n);
    BigInt mulRes = BigInt::modMul(a, b, n);
    BigInt sqRes = BigInt::modSquare(a, n);
    BigInt powRes = BigInt::modPow(a, b, n);

    std::cout << "gcd(a, b)           = "; g.printHex();
    std::cout << "lcm(a, b)           = "; l.printHex();
    std::cout << "(a + b) mod n       = "; addRes.printHex();
    std::cout << "(a - b) mod n       = "; subRes.printHex();
    std::cout << "(a * b) mod n       = "; mulRes.printHex();
    std::cout << "(a ^ 2) mod n       = "; sqRes.printHex();
    std::cout << "(a ^ b) mod n       = "; powRes.printHex();

    std::cout << "\n=== Тести коректності (Пункт Б) ===" << std::endl;

    BigInt left1 = BigInt::modMul(BigInt::modAdd(a, b, n), c, n);
    BigInt mid1 = BigInt::modMul(c, BigInt::modAdd(a, b, n), n);
    BigInt right1 = BigInt::modAdd(BigInt::modMul(a, c, n), BigInt::modMul(b, c, n), n);
    printCheck("1. Дистрибутивність за модулем", (left1 == mid1) && (mid1 == right1));

    uint32_t repeatCount = 105;
    BigInt mulByK = BigInt::modMul(BigInt(repeatCount), a, n);
    BigInt sumByK(0);
    for (uint32_t i = 0; i < repeatCount; ++i) {
        sumByK = BigInt::modAdd(sumByK, a, n);
    }
    printCheck("2. Множення як сума (105 разів) за модулем", mulByK == sumByK);

    BigInt mersennePrime("0x7FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF");
    BigInt phiPrime = mersennePrime - BigInt(1);
    BigInt fermatRes = BigInt::modPow(a, phiPrime, mersennePrime);
    printCheck("3а. Теорема Ферма для простого M_127", fermatRes == BigInt(1));

    BigInt three(3);
    BigInt pow3_79 = three.power(BigInt(79));
    BigInt pow3_80 = pow3_79 * three;
    BigInt phi3_80 = BigInt(2) * pow3_79;
    BigInt euler3Res = BigInt::modPow(a, phi3_80, pow3_80);
    printCheck("3б. Теорема Ейлера для n = 3^80", euler3Res == BigInt(1));

    printCheck("4. Зв'язок НСД та НСК: gcd * lcm == a * b", (g * l) == (a * b));
    printCheck("5. Узгодженість modAdd і modSub", BigInt::modSub(addRes, b, n) == (a % n));
    printCheck("6. Редукція Барретта == звичайне % (множення)", mulRes == ((a * b) % n));
    printCheck("7. Редукція Барретта == звичайне % (квадрат)", sqRes == ((a * a) % n));
}

void runLab2Benchmarks() {
    std::cout << "\n=== Середній час виконання операцій (Пункт В) ===" << std::endl;

    BigInt a("0x8D4F19A23C70E5B691A824D05E6B3F17C04982DA71F36B942A5C08E169D473B7");
    BigInt b("0xB72E94C1058A3D6FE419C7026F3B85A91D904E7CA265F13848C179B09E3D6257");
    BigInt n("0xF3A891C47E205D9B4C16B83F90D4E27A6B581F0C2E97A4D183C605BED7419A2B");
    BigInt mu = BigInt::computeMu(n);

    int fastIters = 10000;
    int midIters = 500;
    int powIters = 20;
    BigInt sink(0);

    std::cout << std::fixed << std::setprecision(2);

    BigInt r = a;
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < fastIters; ++i) {
        r = BigInt::modAdd(r, b, n);
    }
    auto end = std::chrono::high_resolution_clock::now();
    double dur = std::chrono::duration<double, std::micro>(end - start).count() / fastIters;
    std::cout << "modAdd:    " << dur << " мікросекунд" << std::endl;
    sink = sink + r;

    r = a;
    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < fastIters; ++i) {
        r = BigInt::modSub(r, b, n);
    }
    end = std::chrono::high_resolution_clock::now();
    dur = std::chrono::duration<double, std::micro>(end - start).count() / fastIters;
    std::cout << "modSub:    " << dur << " мікросекунд" << std::endl;
    sink = sink + r;

    r = a;
    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < midIters; ++i) {
        r = BigInt::modMul(r, b, n, mu);
    }
    end = std::chrono::high_resolution_clock::now();
    dur = std::chrono::duration<double, std::micro>(end - start).count() / midIters;
    std::cout << "modMul:    " << dur << " мікросекунд" << std::endl;
    sink = sink + r;

    r = a;
    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < midIters; ++i) {
        r = BigInt::modSquare(r, n, mu);
    }
    end = std::chrono::high_resolution_clock::now();
    dur = std::chrono::duration<double, std::micro>(end - start).count() / midIters;
    std::cout << "modSquare: " << dur << " мікросекунд" << std::endl;
    sink = sink + r;

    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < midIters; ++i) {
        BigInt curA = a + BigInt(i);
        r = BigInt::gcd(curA, b);
    }
    end = std::chrono::high_resolution_clock::now();
    dur = std::chrono::duration<double, std::micro>(end - start).count() / midIters;
    std::cout << "gcd:       " << dur << " мікросекунд" << std::endl;
    sink = sink + r;

    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < midIters; ++i) {
        BigInt curA = a + BigInt(i);
        r = BigInt::lcm(curA, b);
    }
    end = std::chrono::high_resolution_clock::now();
    dur = std::chrono::duration<double, std::micro>(end - start).count() / midIters;
    std::cout << "lcm:       " << dur << " мікросекунд" << std::endl;
    sink = sink + r;

    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < powIters; ++i) {
        BigInt curExp = b + BigInt(i);
        r = BigInt::modPow(a, curExp, n);
    }
    end = std::chrono::high_resolution_clock::now();
    dur = std::chrono::duration<double, std::micro>(end - start).count() / powIters;
    std::cout << "modPow:    " << dur << " мікросекунд" << std::endl;
    sink = sink + r;

    if (sink == BigInt(0)) {
        std::cout << " ";
    }
}

void testExtra9() {
    BigInt a("0x8D4F19A23C70E5B691A824D05E6B3F17C04982DA71F36B942A5C08E169D473B7");
    BigInt b("0xB72E94C1058A3D6FE419C7026F3B85A91D904E7CA265F13848C179B09E3D6257");

    BigInt g1 = BigInt::gcdEuclid(a, b);
    BigInt g2 = BigInt::gcd(a, b);
    BigInt l = BigInt::lcm(a, b);

    std::cout << "\n--- Extra 9 ---\n";
    std::cout << "Euclid == Binary: " << (g1 == g2 ? "OK" : "FAIL") << "\n";
    std::cout << "gcd * lcm == a * b: " << ((g1 * l) == (a * b) ? "OK" : "FAIL") << "\n";

    int iters = 100;
    auto t1 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iters; ++i) g1 = BigInt::gcdEuclid(a + BigInt(i), b);
    auto t2 = std::chrono::high_resolution_clock::now();

    auto t3 = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iters; ++i) g2 = BigInt::gcd(a + BigInt(i), b);
    auto t4 = std::chrono::high_resolution_clock::now();

    std::cout << "Euclid: " << std::chrono::duration<double, std::micro>(t2 - t1).count() / iters << " us\n";
    std::cout << "Binary: " << std::chrono::duration<double, std::micro>(t4 - t3).count() / iters << " us\n";
    if (g1 != g2) std::cout << "Mismatch!\n";
}

int main() {
    try {
        runLab2DemoAndTests();
        runLab2Benchmarks();
        testExtra9();
    } catch (const std::exception& e) {
        std::cout << "Помилка: " << e.what() << std::endl;
    }
    return 0;
}