
#ifndef BOT_CLIENT_PLAYING_MANAGER_H
#define BOT_CLIENT_PLAYING_MANAGER_H

#include "bot_client_base_manager.h"
#include "common_bot_command.h"
#include "data_bot_dot.h"

enum class bot_state;

class bot_client_playing_manager : public bot_client_base_manager
{
    Q_OBJECT

public:
    explicit bot_client_playing_manager ();
    virtual ~bot_client_playing_manager () Q_DECL_OVERRIDE;

private:
    void init ();
    void connect_signals ();
    void disconnect_signals ();
    bool is_playing_state () const;

private slots:
    void do_state_changed ( bot_state state );

    void do_set_move ( const QString& json );
    void do_gen_move ( const QString& json );
    void do_undo ();

    void do_move_generated ( int i, int j );
    void do_resign_generated ();
    void do_ground_generated ();

private:
    playing_set_move_bot_command* m_command_set_move;
    playing_gen_move_bot_command* m_command_gen_move;
    playing_undo_bot_command* m_command_undo;
    playing_resign_bot_command* m_command_resign;
    playing_ground_bot_command* m_command_ground;

    data_bot_dot m_generated_dot;

};

#endif
