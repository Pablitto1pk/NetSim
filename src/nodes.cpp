//
// Created by micha on 11.01.2026.
//
#include "nodes.hpp"
#include <cstdlib> // do std::rand()

void PackageSender::send_package() {
    // Sprawdzamy, czy w ogóle mamy paczkę do wysłania i czy mamy dokąd ją wysłać
    if (buffer_ && !receivers_.empty()) {

        // Wybieramy odbiorcę z jednakowym prawdopodobieństwem (wymóg z instrukcji)
        size_t index = std::rand() % receivers_.size();
        IPackageReceiver* receiver = receivers_[index];

        // Przekazujemy paczkę (move semantics!) i czyścimy bufor
        receiver->receive_package(std::move(buffer_.value()));
        buffer_.reset();
    }
}

void Ramp::deliver_goods(Time t) {
    // Sprawdzamy, czy aktualny czas t odpowiada momentowi dostawy.
    // Dostawa następuje w t=1, oraz w każdym t = 1 + n * di.
    // Czyli (t-1) % di == 0.
    if ((t - 1) % di_ == 0) {
        // Tworzymy nową paczkę (klasa Package automatycznie nada jej ID)
        Package p;
        // Przekazujemy do bufora chronionego w PackageSender
        push_package(std::move(p));
    }
}