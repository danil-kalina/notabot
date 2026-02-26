
#ifndef BOT_CLIENT_BASE_MANAGER_H
#define BOT_CLIENT_BASE_MANAGER_H

#include <QObject>

#include <vector>

class simple_bot_command;

class bot_client_base_manager : public QObject
{
    Q_OBJECT

public:
    bot_client_base_manager ();
    virtual ~bot_client_base_manager ();

    void add_command ( simple_bot_command* command );

private:
    std::vector < simple_bot_command* > m_commands;

};

#endif
