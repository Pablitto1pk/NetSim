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
//
// Lukasz 15.01.2026
//
void Worker::do_work(Time t) {
   
    if (!processing_buffer_.has_value() && !q_->empty()) {

        processing_buffer_.emplace(q_->pop());

        startTime_ = t;
    }

    if (processing_buffer_.has_value()) {

        if (t - startTime_ + 1 >= pd_) {

            push_package(std::move(processing_buffer_.value()));

            processing_buffer_.reset();
            startTime_ = 0;
        }
    }
}
//
//
//