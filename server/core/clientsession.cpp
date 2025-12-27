#include "clientsession.h"

ClientSession::ClientSession(int sock, const std::string& name)
    : sock_(sock), name_(name) {}

ClientSession::~ClientSession() {
    // socket closed elsewhere for simplicity
}

int ClientSession::socket() const { return sock_; }
std::string ClientSession::name() const { return name_; }
void ClientSession::setName(const std::string& n) { name_ = n; }
