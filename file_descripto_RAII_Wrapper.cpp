#include <utility>
#include <vector>

// Helper function to simulate closing a file descriptor.
// You MUST call this when releasing a valid resource.
void report_close(int fd);

class FileHandle {
private:
    int fd_ = -1; // TODO: manage this descriptor

public:
    // TODO: take ownership of fd
    explicit FileHandle(int fd)
        : fd_ (fd)
    {}

    // TODO: call report_close(fd_) if this handle owns a valid descriptor
    ~FileHandle() {
        if (fd_ != -1) {
            report_close(fd_);
        }
    }

    // TODO: transfer ownership (leave 'other' with no descriptor)
    FileHandle(FileHandle&& other) {
        fd_ = other.fd_;
        other.fd_ = -1;
    }

    // TODO: transfer ownership (close current, take other's)
    FileHandle& operator=(FileHandle&& other) noexcept {
        if (this != &other) {
            if (fd_ != -1) {
                report_close(fd_);
            }
            fd_ = other.fd_;
            other.fd_ = -1;
        }
        return *this;
    }

    // TODO: Delete Copy Constructor and Assignment
    FileHandle(const FileHandle& other) = delete;

    FileHandle& operator=(FileHandle& other) = delete;

    int get() const {
        return fd_;
    }
};
