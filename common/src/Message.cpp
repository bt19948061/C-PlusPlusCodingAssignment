#include "Message.h"

namespace CLI
{
namespace common
{

Message::Message(uint32_t num, command cmd) : num_(num), 
                                          cmd_(cmd),
                                          timeStamp_(std::chrono::system_clock::now())
{
}

// Public functions

int Message::getNumber()
{
    return num_;
}

command Message::getCommand()
{
    return cmd_;
}

} // common
} // CLI