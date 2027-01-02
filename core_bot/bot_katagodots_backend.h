#ifndef BOT_KATAGODOTS_BACKEND_H
#define BOT_KATAGODOTS_BACKEND_H

#include "bot_engine_backend.h"
#include "data_katagodots_config.h"

#include <QProcess>

#include <memory>
#include <queue>
#include <utility>

class bot_katagodots_backend : public bot_engine_backend
{
    Q_OBJECT

public:
    bot_katagodots_backend ( const QString& app_dir,
                             const QString& data_dir,
                             const QString& logs_dir,
                             QObject* parent = nullptr );
    ~bot_katagodots_backend () override;

    void start_engine ( const QString& model_name, const QString& model_file_path ) override;
    void stop_engine () override;

    bool needs_restart_on_board_size ( int width, int height ) override;
    void apply_default_board_size ( int width, int height ) override;

    void set_battle_rules ( const data_bot_battle_rules& battle_rules ) override;
    void set_start_position ( const data_bot_start_position& start_position ) override;
    void show_board () override;
    void set_move ( const data_bot_dot& dot ) override;
    void gen_move ( const data_bot_dot& dot ) override;
    void undo () override;

    data_katagodots_config get_config () const;
    void load_config ();
    void save_config ( const data_katagodots_config& config );

private:
    QString get_player_position ( const data_bot_dot& dot ) const;
    QString get_player_team ( const data_bot_dot& dot ) const;

    void send_text ( const QString& text, bool to_lock = true );
    void lock ();
    void unlock ();
    bool is_locked () const;
    void send_next ();
    void clear_commands ();

    void process_gtp_response ( const QString& raw_response );

private slots:
    void do_started ();
    void do_finished ();
    void do_error ( QProcess::ProcessError error );
    void do_ready_read_stdout ();
    void do_ready_read_stderr ();

private:
    std::unique_ptr < QProcess > m_process;

    QString m_katagodots_dir;
    QString m_logs_dir;
    QString m_config_file_path;

    data_katagodots_config m_config;

    QString m_stdout_buffer;
    QString m_current_command_sent;

    bool m_is_ready = false;
    bool m_is_locked = false;
    std::queue < std::pair < QString, bool > > m_commands;
};

#endif
