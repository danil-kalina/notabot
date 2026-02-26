
#ifndef BOT_CLIENT_COMMANDS_HANDLER_H
#define BOT_CLIENT_COMMANDS_HANDLER_H

#include "bot_command.h"

#include <QObject>

class simple_bot_command;
class bot_client_manager;
class text_bot_command;
class binary_bot_command;

class bot_client_commands_handler : public QObject
{
    Q_OBJECT

public:
    bot_client_commands_handler ( bot_client_manager* manager );
    virtual ~bot_client_commands_handler ();

public:
    void add ( simple_bot_command* command );
    void del ( simple_bot_command* command );

    bool contains ( const text_bot_command& data );
    bool contains ( const binary_bot_command& data );

    int id ( const QString& name );
    QString name ( int id );

private:
    bool contains ( int id ) const;
    void populate_commands ();

private Q_SLOTS:
    void do_send_text ( const text_bot_command& data );
    void do_send_bin ( const binary_bot_command& data );

public:
    void receive ( const text_bot_command& data );
    void receive ( const binary_bot_command& data );
    void parse ( binary_bot_command& data );

private:
    bot_client_manager* m_manager;

    static constexpr int c_max_commands_count = static_cast < int > ( bot_command::COUNT );
    simple_bot_command* m_commands [ c_max_commands_count ];
    std::map < QString, int > m_command_name_to_index;

};

#endif
