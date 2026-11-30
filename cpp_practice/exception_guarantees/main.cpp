#include <iostream>
#include <stdexcept>
#include <vector>
#include <algorithm>

struct Job {
    int id;

    explicit Job(int id) : id(id) {
        if (id == 40) {
            throw std::runtime_error("ID = 40 is invalid ID");
        }
    }
};

struct TrackedJob {
    int id;
    inline static int copies = 0;
    inline static int moves = 0;

    TrackedJob(int id) : id(id) {};

    TrackedJob(const TrackedJob& other) : id(other.id) {
        copies++;
    }

    TrackedJob(TrackedJob&& other) noexcept : id(other.id) {
        moves++;
    }
};

class JobQueue {
public:
    JobQueue() = default;
    JobQueue(const JobQueue&) = delete;
    JobQueue(JobQueue&&) = delete;

    [[nodiscard]] bool AppendBatch(const std::vector<int>& ids) noexcept {
        if (ids.empty()) {
            return true;
        }

        try {
            std::vector<Job> tempQueue_;
            tempQueue_.reserve(queue_.size() + ids.size());
            tempQueue_.insert(tempQueue_.end(), queue_.begin(), queue_.end());
            for (int id : ids) {
                if (id <= 0) {
                    throw std::invalid_argument("id can't be less or equal to zero");
                }
                tempQueue_.emplace_back(id);
            }
            swap(queue_, tempQueue_);
            return true;
        } catch (const std::exception& e) {
            std::cout << e.what() << "\n";
            return false;
        }
    }

    void Print() {
        for (const Job& job : queue_) {
            std::cout << job.id << " ";
        }
        std::cout << "\n";
    }

private:
    std::vector<Job> queue_;
};

int main() {
    JobQueue jq;
    jq.Print();

    if (jq.AppendBatch({10, 20})) {};
    jq.Print();

    if (jq.AppendBatch({30, 40, 50})) {};
    jq.Print();

    if (jq.AppendBatch({60})) {};
    jq.Print();


    std::cout << "\n";

    std::vector<TrackedJob> tjv;
    tjv.emplace_back(10);
    tjv.emplace_back(20);
    tjv.emplace_back(30);
    tjv.emplace_back(40);
    tjv.emplace_back(50);
    tjv.emplace_back(60);
    tjv.emplace_back(70);
    tjv.emplace_back(80);

    std::cout << "Copies: " << TrackedJob::copies << "\n";
    std::cout << "Moves: " << TrackedJob::moves << "\n";

    return 0;
}
