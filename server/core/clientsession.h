#pragma once
#include <string>

class ClientSession {
public:
    ClientSession(int sock, const std::string& name = "");
    ~ClientSession();

    int socket() const;
    std::string name() const;
    void setName(const std::string& n);

private:
    int sock_;
    std::string name_;
};
