#include "mainwindow.h"
#include "createchatdialog.h" 
#include "joinchatdialog.h"   
#include "chatwindow.h"       
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QStackedWidget>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), client(new Client(this))
{
    setWindowTitle("Local Chat System (Client)");
    resize(520, 420);

    stack = new QStackedWidget(this);

    homeWidget = new QWidget(this);
    auto *v = new QVBoxLayout(homeWidget);
    auto *title = new QLabel("<h2>Local Chat System</h2>", homeWidget);
    title->setAlignment(Qt::AlignCenter);
    v->addWidget(title);

    auto *btnLayout = new QHBoxLayout();
    auto *createBtn = new QPushButton("Create Chat", homeWidget);
    auto *joinBtn = new QPushButton("Join Chat", homeWidget);
    createBtn->setMinimumSize(160, 44);
    joinBtn->setMinimumSize(160, 44);
    btnLayout->addStretch();
    btnLayout->addWidget(createBtn);
    btnLayout->addSpacing(30);
    btnLayout->addWidget(joinBtn);
    btnLayout->addStretch();

    v->addStretch();
    v->addLayout(btnLayout);
    v->addStretch();

    statusLabel = new QLabel("Status: Ready", homeWidget);
    statusLabel->setAlignment(Qt::AlignCenter);
    v->addWidget(statusLabel);

    stack->addWidget(homeWidget);
    setCentralWidget(stack);

    connect(createBtn, &QPushButton::clicked, this, &MainWindow::onCreateClicked);
    connect(joinBtn, &QPushButton::clicked, this, &MainWindow::onJoinClicked);

    // The MainWindow should *always* listen to the client.
    connect(client, &Client::chatJoined, this, &MainWindow::onChatJoined);
    connect(client, &Client::errorOccurred, this, &MainWindow::onClientError);
    
    // --- THIS IS THE CORRECTED LINE ---
    connect(client, &Client::infoMessage, this, &MainWindow::setStatus);
    // ----------------------------------
}

MainWindow::~MainWindow() {
    client->disconnectFromServer();
}

Client *MainWindow::getClient() const {
    return client;
}

void MainWindow::onCreateClicked() {
    CreateChatDialog dlg(client, this);
    dlg.exec();
}

void MainWindow::onJoinClicked() {
    JoinChatDialog dlg(client, this);
    dlg.exec();
}

void MainWindow::setStatus(const QString &s) {
    // --- THIS IS THE CORRECTED LINE ---
    statusLabel->setText("Status: " + s);
    // ----------------------------------
}

void MainWindow::onChatJoined(const QString &chatId)
{
    setStatus("Chat active: " + chatId);
    
    ChatWindow *w = new ChatWindow(client, chatId, this);
    
    // Add the new chat window to the stack
    stack->addWidget(w);
    
    // Switch the view to the new chat window
    stack->setCurrentWidget(w);
    
    connect(w, &ChatWindow::leftChat, this, [this, w](){
        client->disconnectFromServer();
        
        // Switch view back to the home screen
        stack->setCurrentWidget(homeWidget);
        
        // Remove the chat window widget from the stack
        stack->removeWidget(w);
        w->deleteLater(); // Clean up memory
        
        setStatus("Ready");
    });
}

void MainWindow::onClientError(const QString &msg)
{
    // Don't show timeout errors if we're just waiting
    if (msg.contains("Network operation timed out")) {
        // You could show it, but it might be confusing if idle
        // setStatus("Status: Idle timeout");
        return; 
    }
    setStatus("Error: " + msg);
}
