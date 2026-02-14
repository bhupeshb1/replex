#pragma once
#include "replex.h" // Ensure this path is correct relative to include dirs

extern "C" {
    void foo(int x); // Note: Update signature to match usage if needed
    extern int bar;
}

// Global exports definition using Pairs
// We must declare this size clearly so we can use it in the template
static std::array<std::pair<const char*, void*>, 2> g_exports = {
    std::make_pair("foo", nullptr),
    std::make_pair("bar", nullptr)
};

class TestModule : public RePlexModule<TestModule, g_exports.size()> {
public:
    // Pass the storage array to the base constructor
    TestModule() : RePlexModule(g_exports) {}

    static void Foo(int input) {
        // Use the new Template Index syntax: Index 0, Return void
        GetInstance().template Execute<0, void>(input); 
    }

    static int GetBar() {
        // Use the new Template Index syntax: Index 1, Type int
        // Note: The tutorial had specific order <1, type>, make sure it matches base
        return *GetInstance().template GetVar<1, decltype(bar)>();
    }

protected:
    virtual const char* GetPath() const override {
        #ifdef DEBUG
            return "bin/Debug/libRePlexTest.so"; // Check your extension (.so for Linux, .dylib for Mac)
        #else
            return "bin/Release/libRePlexTest.so";
        #endif
    }

    // FIX: Return type must match the Base class 'Symbols' type
    virtual std::array<std::pair<const char*, void*>, 2>& GetSymbols() const override {
        return g_exports;
    }
};
