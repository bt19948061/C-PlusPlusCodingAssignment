
#include <chrono>
#include <ctime>

namespace CLI
{
namespace common
{

enum class command
{
    Insert = 0,
    DeleteOne,
    PrintAll,
    DeleteAll,
    Find
};

class Message
{
public:
    Message(uint32_t num, command cmd);
    Message() = default;
    // Copyable and movable
    // Copy
    Message(const Message& other) = default;
    Message& operator=(const Message& other) = default;

    // Move
    Message(Message&& other) = default;
    Message& operator=(Message&& other) = default;
    int getNumber();
    command getCommand();
private:
    uint32_t num_;
    std::chrono::time_point<std::chrono::system_clock> timeStamp_;
    command cmd_;
};

} // CLI
} // common