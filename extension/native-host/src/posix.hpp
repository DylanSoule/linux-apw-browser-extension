#pragma once

#include <unistd.h>
#include <utility>
#include <spawn.h>
#include <system_error>
#include <stdexcept>

class UniqueFd {
    public:
        explicit UniqueFd(int fd = -1) noexcept
        : fd_(fd) {}

        UniqueFd(const UniqueFd&) = delete;

        UniqueFd& operator=(const UniqueFd&) = delete;

        UniqueFd(UniqueFd&& other) noexcept : fd_(std::exchange(other.fd_, -1)) {}

        UniqueFd& operator=(UniqueFd&& other) noexcept {
            if (this != &other) {
                reset();
                fd_ = std::exchange(other.fd_, -1);
            }

            return *this;
        }

        ~UniqueFd() {
            reset();
        }

        void reset(int new_fd = -1) noexcept {
            if (fd_ != -1) {
                ::close(fd_);
            }
            fd_ = new_fd;
        }

        int get() const noexcept {
            return fd_;
        }

        explicit operator bool() const noexcept {
            return fd_ != -1;
        }

        int release() noexcept {
            return std::exchange(fd_, -1);
        }

    private:
        int fd_;
};

struct Pipe {
    UniqueFd write;
    UniqueFd read;

    static Pipe create() {
        int fds[2];

        if(::pipe(fds) == -1) {
            throw std::system_error(
                errno,
                std::generic_category(),
                "pipe"
            );
        }

        return {
            UniqueFd(fds[0]),
            UniqueFd(fds[1])
        };
    }
};

class SpawnActions {
    public:
        SpawnActions() {
            int res = posix_spawn_file_actions_init(&actions_);
            if (res != 0) {
                throw std::system_error(
                    res,
                    std::generic_category(),
                    "posix_spawn_file_actions_init"
                );
            }
            initialized_ = true;
        }

        ~SpawnActions() {
            if (initialized_) {
                posix_spawn_file_actions_destroy(&actions_);
            }
        }

        SpawnActions(const SpawnActions&) = delete;
        SpawnActions& operator=(const SpawnActions&) = delete;
        
        posix_spawn_file_actions_t* get() {
            return &actions_;
        }


    private:
        posix_spawn_file_actions_t actions_;
        bool initialized_;
};