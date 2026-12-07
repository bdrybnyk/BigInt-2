    #include <iostream>
    #include <vector>
    #include <string>
    #include <iomanip>
    #include <cstdint>
    #include <utility>
    #include <stdexcept>

    class BigInt {
    private:
        std::vector<uint32_t> myNumbers;

        void remZero() {
            while (myNumbers.size() > 1 && myNumbers.back() == 0) 
            {
                myNumbers.pop_back();
            }
        }

        int comparison(const BigInt& other) const {
            if (myNumbers.size() != other.myNumbers.size()) 
            {
                return myNumbers.size() > other.myNumbers.size() ? 1 : -1;
            }
            
            for (int i = myNumbers.size() - 1; i >= 0; --i) 
            {
                if (myNumbers[i] > other.myNumbers[i]) return 1;
                if (myNumbers[i] < other.myNumbers[i]) return -1;
            }
            
            return 0;
        }

        BigInt simpleMultiply(uint32_t digit) const {
            BigInt res;
            res.myNumbers.clear();
            uint32_t carry = 0;

            for (size_t i = 0; i < myNumbers.size(); ++i) 
            {
                uint64_t temp = static_cast<uint64_t>(myNumbers[i]) * digit + carry;
                res.myNumbers.push_back(static_cast<uint32_t>(temp & 0xFFFFFFFF));
                carry = static_cast<uint32_t>(temp >> 32);
            }
            if (carry > 0)
            {
                res.myNumbers.push_back(carry);
            }
            return res;
        }

        void leftshiftNumber(size_t s) {
            if (s == 0 || (myNumbers.size() == 1 && myNumbers[0] == 0)) return;
            myNumbers.insert(myNumbers.begin(), s, 0);
        }

        int bitLength() const {
            if (myNumbers.empty() || (myNumbers.size() == 1 && myNumbers[0] == 0)) return 0;
            int bits = (myNumbers.size() - 1) * 32;
            uint32_t last = myNumbers.back();
            while (last > 0) 
            {
                bits++;
                last >>= 1;
            }
            return bits;
        }

        BigInt leftshiftBits(int s) const {
            if (s == 0) return *this;
            BigInt res;
            res.myNumbers.clear();
            int shiftBlock = s / 32;
            int ShiftBit = s % 32;
            res.myNumbers.insert(res.myNumbers.end(), shiftBlock, 0);

            uint32_t carry = 0;
            for (size_t i = 0; i < myNumbers.size(); ++i) 
            {
                uint32_t c = myNumbers[i];
                uint32_t newBlock = (c << ShiftBit) | carry;
                res.myNumbers.push_back(newBlock);
                if (ShiftBit > 0) 
                {
                    carry = c >> (32 - ShiftBit);
                } else 
                {
                    carry = 0;
                }
            }
            if (carry > 0) 
            {
                res.myNumbers.push_back(carry);
            }
            return res;
        }

        std::pair<BigInt, BigInt> divide(const BigInt& other) const {
            if (other == BigInt(0)) {
                throw std::invalid_argument("Помилка. дільник рівний 0");
            }

            int k = other.bitLength();
            BigInt R = *this;
            BigInt Q(0);

            while (R >= other) 
            {
                int t = R.bitLength();    
                BigInt C = other.leftshiftBits(t - k);
                if (R < C) {
                    t = t - 1;
                    C = other.leftshiftBits(t - k);
                }
                R = R - C;
                BigInt bit(1);
                bit = bit.leftshiftBits(t - k);
                Q = Q + bit;
            }

            return {Q, R};
        }

        int getBit(int i) const {
            int blockIndex = i / 32;
            int bitIndex = i % 32;
            if (blockIndex >= myNumbers.size()) return 0;
            return (myNumbers[blockIndex] >> bitIndex) & 1;
        }

        bool isZero() const {
            return myNumbers.empty() || (myNumbers.size() == 1 && myNumbers[0] == 0);
        }

        bool isEven() const {
            if (myNumbers.empty()) {
                return true;
            }
            return (myNumbers[0] & 1) == 0;
        }

        void div2() {
            for (size_t i = 0; i < myNumbers.size(); ++i) {
                myNumbers[i] >>= 1;
                if (i + 1 < myNumbers.size()) {
                    if (myNumbers[i + 1] & 1) {
                        myNumbers[i] |= (1U << 31);
                    }
                }
            }
            remZero();
        }

        BigInt killLastDigits(size_t k) const {
            if (k == 0) {
                return *this;
            }
            if (k >= myNumbers.size()) {
                return BigInt(0);
            }
            BigInt res;
            res.myNumbers.clear();
            for (size_t i = k; i < myNumbers.size(); ++i) {
                res.myNumbers.push_back(myNumbers[i]);
            }
            res.remZero();
            return res;
        }

    public:
        BigInt() {
            myNumbers.push_back(0);
        }

        BigInt(uint32_t number) {
            myNumbers.push_back(number);
        }

        BigInt(std::string hex) {
            if (hex.length() >= 2 && hex[0] == '0' && (hex[1] == 'x' || hex[1] == 'X')) 
            {
                hex = hex.substr(2);
            }
            if (hex.empty()) 
            {
                myNumbers.push_back(0);
                return;
            }
            for (int i = hex.length(); i > 0; i -= 8) {
                int length = 8;
                int start = i - length;
                if (start < 0) 
                {
                    length = i;
                    start = 0;
                }
                std::string block = hex.substr(start, length);
                
                uint32_t hblock = std::stoul(block, nullptr, 16);
                myNumbers.push_back(hblock);
            }
            remZero();
        }

        void printHex() const {
            std::cout << std::hex << std::uppercase << myNumbers.back();
            for (int i = myNumbers.size() - 2; i >= 0; --i) 
            {
                std::cout << std::setfill('0') << std::setw(8) << myNumbers[i];
            }
            std::cout << std::dec << std::endl;
        } 

        /// перевантаження від comparison
        bool operator==(const BigInt& other) const {
            return comparison(other) == 0; 
        }
        bool operator!=(const BigInt& other) const {
            return comparison(other) != 0; 
        }
        bool operator<(const BigInt& other) const  {
            return comparison(other) < 0; 
        }
        bool operator>(const BigInt& other) const  {
            return comparison(other) > 0; 
        }
        bool operator<=(const BigInt& other) const {
            return comparison(other) <= 0; 
        }
        bool operator>=(const BigInt& other) const {
            return comparison(other) >= 0;
        }
        //перевантаження  від ділення
        BigInt operator/(const BigInt& other) const {
            return divide(other).first;
        }
        BigInt operator%(const BigInt& other) const {
            return divide(other).second;
        }
        
        //перевантаження +
        BigInt operator+(const BigInt& other) const {
            BigInt res;
            res.myNumbers.clear();

            uint32_t carry = 0;
            size_t maxSize = std::max(myNumbers.size(), other.myNumbers.size());
            for (size_t i = 0; i < maxSize || carry > 0; ++i) 
            {
                uint64_t sum = carry;
                if (i < myNumbers.size()) 
                {
                    sum += myNumbers[i];
                }
                if (i < other.myNumbers.size()) 
                {
                    sum += other.myNumbers[i];
                }
                res.myNumbers.push_back(sum & 0xFFFFFFFF);
                carry = sum >> 32;
            }

            return res;
        }

        //перевантаження -
        BigInt operator-(const BigInt& other) const {
            if (*this < other) {
                throw std::invalid_argument("результат віднімання - від'ємне число!");
            }

            BigInt res;
            res.myNumbers.clear();

            uint32_t borrow = 0;
            for (size_t i = 0; i < myNumbers.size(); ++i) 
            {
                int64_t temp = static_cast<int64_t>(myNumbers[i]) - borrow;
                if (i < other.myNumbers.size()) 
                {
                    temp -= other.myNumbers[i];
                }

                if (temp >= 0) 
                {
                    res.myNumbers.push_back(static_cast<uint32_t>(temp));
                    borrow = 0;
                } 
                else 
                {
                    res.myNumbers.push_back(static_cast<uint32_t>(temp + (1ULL << 32)));
                    borrow = 1;
                }
            }
            res.remZero();

            return res;
        }
        //перевантаження *
        BigInt operator*(const BigInt& other) const {
            BigInt res(0);
            for (size_t i = 0; i < other.myNumbers.size(); ++i) 
            {
                BigInt temp = this->simpleMultiply(other.myNumbers[i]);
                temp.leftshiftNumber(i);
                res = res + temp;
            }

            res.remZero();
            return res;
        }
        BigInt power(const BigInt& exponent) const {
            BigInt C(1);
            int m = exponent.bitLength();
            
            if (m == 0) return C;

            for (int i = m - 1; i >= 0; --i) 
            {
                if (exponent.getBit(i) == 1) {
                    C = C * (*this);
                }
                if (i != 0) 
                {
                    C = C * C;
                }
            }
            
            return C;
        }
        static BigInt gcd(BigInt a, BigInt b) {
            if (a.isZero()) {
                return b;
            }
            if (b.isZero()) {
                return a;
            }

            int shift = 0;
            while (a.isEven() && b.isEven()) {
                a.div2();
                b.div2();
                shift++;
            }

            while (a.isEven()) {
                a.div2();
            }

            while (!b.isZero()) {
                while (b.isEven()) {
                    b.div2();
                }
                if (a > b) {
                    std::swap(a, b);
                }
                b = b - a;
            }

            return a.leftshiftBits(shift);
        }

        static BigInt lcm(const BigInt& a, const BigInt& b) {
            if (a.isZero() || b.isZero()) {
                return BigInt(0);
            }
            return (a / gcd(a, b)) * b;
        }
        static BigInt modAdd(const BigInt& a, const BigInt& b, const BigInt& n) {
            if (n.isZero()) {
                throw std::invalid_argument("Модуль не може дорівнювати 0");
            }
            BigInt x = (a >= n) ? (a % n) : a;
            BigInt y = (b >= n) ? (b % n) : b;
            BigInt sum = x + y;
            if (sum >= n) {
                sum = sum - n;
            }
            return sum;
        }

        static BigInt modSub(const BigInt& a, const BigInt& b, const BigInt& n) {
            if (n.isZero()) {
                throw std::invalid_argument("Модуль не може дорівнювати 0");
            }
            BigInt x = (a >= n) ? (a % n) : a;
            BigInt y = (b >= n) ? (b % n) : b;
            if (x >= y) {
                return x - y;
            }
            return (x + n) - y;
        }
        static BigInt computeMu(const BigInt& n) {
            if (n.isZero()) {
                throw std::invalid_argument("Модуль не може дорівнювати 0");
            }
            size_t k = n.myNumbers.size();
            BigInt base(1);
            base.leftshiftNumber(2 * k);
            return base / n;
        }

        static BigInt barrettReduction(const BigInt& x, const BigInt& n, const BigInt& mu) {
            if (n.isZero()) {
                throw std::invalid_argument("Модуль не може дорівнювати 0");
            }
            if (x < n) {
                return x;
            }
            size_t k = n.myNumbers.size();
            if (x.myNumbers.size() > 2 * k) {
                return x % n;
            }
            BigInt q = x.killLastDigits(k - 1);
            q = q * mu;
            q = q.killLastDigits(k + 1);
            BigInt r = x - q * n;
            while (r >= n) {
                r = r - n;
            }
            return r;
        }

        static BigInt modMul(const BigInt& a, const BigInt& b, const BigInt& n, const BigInt& mu) {
            if (n.isZero()) {
                throw std::invalid_argument("Модуль не може дорівнювати 0");
            }
            BigInt x = (a >= n) ? (a % n) : a;
            BigInt y = (b >= n) ? (b % n) : b;
            return barrettReduction(x * y, n, mu);
        }

        static BigInt modMul(const BigInt& a, const BigInt& b, const BigInt& n) {
            return modMul(a, b, n, computeMu(n));
        }

        static BigInt modSquare(const BigInt& a, const BigInt& n, const BigInt& mu) {
            return modMul(a, a, n, mu);
        }

        static BigInt modSquare(const BigInt& a, const BigInt& n) {
            return modMul(a, a, n, computeMu(n));
        }
        static BigInt modPow(const BigInt& base, const BigInt& exp, const BigInt& n) {
            if (n.isZero()) {
                throw std::invalid_argument("Модуль не може дорівнювати 0");
            }
            if (n == BigInt(1)) {
                return BigInt(0);
            }
            BigInt res(1);
            BigInt a = (base >= n) ? (base % n) : base;
            BigInt mu = computeMu(n);
            int m = exp.bitLength();
            for (int i = 0; i < m; ++i) {
                if (exp.getBit(i) == 1) {
                    res = barrettReduction(res * a, n, mu);
                }
                if (i + 1 < m) {
                    a = barrettReduction(a * a, n, mu);
                }
            }
            return res;
        }
        static BigInt gcdEuclid(BigInt a, BigInt b) {
            while (!b.isZero()) {
                a = a % b;
                std::swap(a, b);
            }
            return a;
        }
    };