
#ifndef BOT_KATAGODOTS_MANAGER_H
#define BOT_KATAGODOTS_MANAGER_H

#include "data_katagodots_config.h"

#include <QThread>
#include <QProcess>

#include <queue>

struct data_bot_battle_rules;
struct data_bot_start_position;
struct data_bot_dot;

class QMutex;

class bot_katagodots_manager : public QThread
{
    Q_OBJECT

public:
    explicit bot_katagodots_manager ();
    virtual ~bot_katagodots_manager () Q_DECL_OVERRIDE;

    bool is_ready_to_play () const;
    QString get_info () const;
    data_katagodots_config get_config () const;
    std::vector < QString > get_models_list () const;
    QString get_selected_model () const;

    void save_config ( data_katagodots_config& config );
    void load_config ();

    void restart ();
    void set_model ( const QString& model_name );
    void set_battle_rules ( const data_bot_battle_rules& battle_rules );
    void set_start_position ( const data_bot_start_position& start_position );
    void show_board ();
    void set_move ( const data_bot_dot& dot );
    void gen_move ( const data_bot_dot& dot );
    void undo ();

signals:
    void on_ready_to_play_changed ();
    void on_info ();
    void on_models_list_changed ();
    void on_selected_model_changed ();

    void on_move_generated ( int x, int y );
    void on_resign_generated ();
    void on_ground_generated ();

    void on_error ();

private:
    void init ();

    QString get_player_position ( const data_bot_dot& dot );
    QString get_player_team ( const data_bot_dot& dot );

    void send_text ( const QString& text, bool to_lock = false );

    void force_stop ();
    void fill_models_list ();
    void select_last_model ();
    bool contains_model ( const QString& model_name );
    std::vector < QString >::iterator find_model ( const QString& model_name );

    void lock ();
    void unlock ();
    bool is_locked () const;
    void send_next ();
    void clear_commands ();

private slots:
    void do_init ( const QString& app_dir, const QString& data_dir, const QString& models_dir, const QString& logs_dir, const QString& selected_model );
    void do_save_config ( const data_katagodots_config& config );
    void do_load_config ();

    void do_restart ();
    void do_set_model ( const QString& model_name );
    void do_set_battle_rules ( const data_bot_battle_rules& battle_rules );
    void do_set_start_position ( const data_bot_start_position& start_position );
    void do_show_board ();
    void do_set_move ( const data_bot_dot& dot );
    void do_gen_move ( const data_bot_dot& dot );
    void do_undo ();

    void do_started ();
    void do_finished ();
    void do_error ( QProcess::ProcessError error );
    void do_ready_read ();

private:
    std::unique_ptr < QProcess > m_process;
    std::unique_ptr < QMutex > m_mutex_lock_data;

    data_katagodots_config m_config;

    bool m_is_ready_to_play = false;
    QString m_info;

    QString m_current_command_sent;

    QString m_app_dir;
    QString m_data_dir;
    QString m_models_dir;
    QString m_logs_dir;
    QString m_katagodots_dir;
    QString m_config_file_path;

    const int m_secs_wait = 60; // 60 secs

    bool m_is_locked = false;
    std::queue < std::pair < QString, bool > > m_commands;

    std::vector < QString > m_models;
    QString m_selected_model;

};

#endif
