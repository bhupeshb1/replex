#pragma once
#include <array>
#include <utility>
#include <string>
#include <dlfcn.h>
#include <stdexcept>

// Define the array type once so everyone uses the exact same type
using SymbolArray = std::array<std::pair<const char*, void*>, 2>; 
// Note: In a real generic class, the '2' would be a template param, 
// but for this specific tutorial stage, the user often hardcodes or typedefs it.
// Better generic approach below:

template <typename E, size_t NumSymbols>
class RePlexModule {
public:
    // Typedef for the array of pairs
    using Symbols = std::array<std::pair<const char*, void*>, NumSymbols>;

    static void LoadLibrary() { GetInstance().Load(); }
    static void ReloadLibrary() { GetInstance().Reload(); }

protected:
    static E& GetInstance() {
        static E instance;
        return instance;
    }

    // Pure virtuals
    virtual const char* GetPath() const = 0;
    virtual Symbols& GetSymbols() const = 0; // Return type is now Pairs, not just char*

    // --- FIX: Add the Template-Index versions of Execute and GetVar ---

    // Usage: Execute<0, void>(args...)
    template <size_t Index, typename Ret, typename ... Args>
    Ret Execute(Args ... args) {
        // No runtime lookup needed; we use the compile-time index
        auto& symbol = m_symbols[Index]; 
        return reinterpret_cast<Ret(*)(Args...)>(symbol.second)(args...);
    }

    // Usage: GetVar<1, int>()
    template <size_t Index, typename T>
    T* GetVar() {
        auto& symbol = m_symbols[Index];
        return static_cast<T*>(symbol.second);
    }

    // Constructor to bind the reference
    RePlexModule(Symbols& symbols) : m_symbols(symbols) {}

private:
    void Load() {
        m_libHandle = dlopen(GetPath(), RTLD_NOW);
        LoadSymbols();
    }

    void Reload() {
        if (m_libHandle) dlclose(m_libHandle);
        // Reset pointers to nullptr
        for (auto& sym : m_symbols) sym.second = nullptr;
        Load();
    }

    void LoadSymbols() {
        for (auto& symbol : m_symbols) {
            // symbol.first is the name, symbol.second is the pointer we fill
            symbol.second = dlsym(m_libHandle, symbol.first);
        }
    }

    void* m_libHandle = nullptr;
    Symbols& m_symbols; // Reference to the storage in the derived class
};
