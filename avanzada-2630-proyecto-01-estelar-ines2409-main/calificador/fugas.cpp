// Contador de arreglos: cuantos se pidieron con new[] y cuantos se
// devolvieron con delete[]. El calificador compila este archivo junto con el
// suyo para el criterio 🧹.
//
// Solo se cuentan las formas de arreglo. std::string y los flujos de iostream
// piden memoria con el new de un solo objeto, asi que no ensucian la cuenta:
// lo que quede aqui sin devolver es memoria suya.
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <new>

namespace {
long pedidos = 0;
long sueltos = 0;

struct Reporte {
    ~Reporte() {
        std::fprintf(stderr, "FUGAS=%ld/%ld\n", sueltos, pedidos);
    }
};
Reporte reporte;
}  // namespace

void* operator new[](std::size_t n) {
    void* p = std::malloc(n ? n : 1);
    if (!p) {
        throw std::bad_alloc();
    }
    pedidos++;
    sueltos++;
    return p;
}

void* operator new[](std::size_t n, const std::nothrow_t&) noexcept {
    void* p = std::malloc(n ? n : 1);
    if (p) {
        pedidos++;
        sueltos++;
    }
    return p;
}

void operator delete[](void* p) noexcept {
    if (p) {
        sueltos--;
        std::free(p);
    }
}

void operator delete[](void* p, std::size_t) noexcept {
    if (p) {
        sueltos--;
        std::free(p);
    }
}

void operator delete[](void* p, const std::nothrow_t&) noexcept {
    if (p) {
        sueltos--;
        std::free(p);
    }
}
