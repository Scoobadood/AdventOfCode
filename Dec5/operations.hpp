#pragma once

// Each button is modeled by a subclass of Operation.

struct Operation {
    virtual ~Operation() = default;

    virtual int operator()(int input) const = 0;
    virtual std::string to_string() const = 0;
};

struct OperationA : Operation {
    OperationA(int n) : _n{n} {
    }

    int operator()(int input) const override {
        return (input * 10) + _n;
    };

    std::string to_string() const override {
        return std::format("[{}]", _n);
    };


private:
    int _n;
};

struct OperationMulA : Operation {
    OperationMulA(int n) : _n{n} {
    }

    int operator()(int input) const override {
        return _n * input;
    };
    std::string to_string() const override {
        return std::format("[*{}]", _n);
    };

private:
    int _n;
};

struct OperationDivA : Operation {
    OperationDivA(int n) : _n{n} {
    }

    int operator()(int input) const override {
        return input / _n;
    };
    std::string to_string() const override {
        return std::format("[/{}]", _n);
    };

private:
    int _n;
};

struct OperationRemapAB : Operation {
    OperationRemapAB(int a, int b) : _a{a}, _b{b} {
    }

    int operator()(int input) const override {
        int out = 0;
        int mul = 1;
        while (true) {
            auto digit = input % 10;
            input = input / 10;
            if (digit == _a) out += (_b * mul);
            else out += (digit * mul);
            mul *= 10;
            if (input == 0) break;
        }
        return out;
    };
    std::string to_string() const override {
        return std::format("[{}->{}]", _a, _b);
    };

private:
    int _a, _b;;
};

struct OperationOct : Operation {
    int operator()(int input) const override {
        int out = 0;
        int mul = 1;
        while (true) {
            auto digit = input % 8;
            input = input / 8;
            out += digit * mul;
            mul *= 10;
            if (input == 0) break;
        }
        return out;
    };
    std::string to_string() const override {
        return "[oct]";
    };
};

struct OperationBksp : Operation {
    int operator()(int input) const override {
        return input / 10;
    };
    std::string to_string() const override {
        return "[bksp]";
    };
};