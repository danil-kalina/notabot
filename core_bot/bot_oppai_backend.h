#ifndef BOT_OPPAI_BACKEND_H
#define BOT_OPPAI_BACKEND_H

#include "bot_engine_backend.h"
#include "data_bot_battle_rules.h"
#include "data_oppai_config.h"

#include <QByteArray>
#include <QElapsedTimer>
#include <QJsonObject>
#include <QProcess>
#include <QTimer>

#include <deque>
#include <memory>
#include <vector>

class bot_oppai_backend : public bot_engine_backend
{
    Q_OBJECT

public:
    bot_oppai_backend ( const QString& app_dir,
                        const QString& data_dir,
                        const QString& logs_dir,
                        QObject* parent = nullptr );
    ~bot_oppai_backend () override;

    void start_engine ( const QString& model_name, const QString& model_file_path ) override;
    void stop_engine () override;

    bool needs_restart_on_board_size ( int width, int height ) override;

    void set_battle_rules ( const data_bot_battle_rules& battle_rules ) override;
    void set_start_position ( const data_bot_start_position& start_position ) override;
    void show_board () override;
    void set_move ( const data_bot_dot& dot ) override;
    void gen_move ( const data_bot_dot& dot ) override;
    void undo () override;

    void stop_game () override;

private:
    enum class request_kind
    {
        warmup_init,
        warmup_put,
        warmup_analyze,
        init,
        put_point,
        put_generated_move,
        undo,
        analyze
    };

    struct pending_request
    {
        request_kind kind = request_kind::init;
        QByteArray payload;
        int team_id = 0;
        int x = 0;
        int y = 0;
        double weight = 0.0;
        int candidate_count = 0;
        int timeout_ms = 0;
        bool cancelled = false;
    };

    struct move_record
    {
        int x = 0;
        int y = 0;
        int team_id = 0;
    };

    struct candidate_move
    {
        int x = 0;
        int y = 0;
        double weight = 0.0;
    };

    void load_config ();
    QString resolve_work_dir () const;
    QString resolve_cli_path ( const QString& work_dir ) const;
    QString resolve_model_config ( const QString& work_dir, const QString& model_file_path ) const;
    QString resolve_log_file_path () const;
    QString format_info_html () const;

    static QString team_to_oppai_player ( int team_id );
    static QByteArray serialize_json_line ( const QJsonObject& obj );

    void enqueue_request ( pending_request req, bool front = false );
    void send_next_request ();
    void send_stop_signal ();
    void handle_response_line ( const QByteArray& line );
    void finish_warmup ();
    void try_next_generated_candidate ();

    void ensure_initialized ();
    void enqueue_init ( int width, int height, int komi_x_2, bool is_warmup = false );
    void enqueue_put_point ( int x, int y, int team_id, request_kind kind = request_kind::put_point, double weight = 0.0, int candidate_count = 0, bool front = false );
    void compute_search_budget ( QJsonObject& out_constraint, int& out_watchdog_ms, QString& out_desc ) const;

private slots:
    void do_started ();
    void do_finished ( int exit_code, QProcess::ExitStatus exit_status );
    void do_error ( QProcess::ProcessError error );
    void do_ready_read_stdout ();
    void do_watchdog_timeout ();

private:
    std::unique_ptr < QProcess > m_process;
    std::unique_ptr < QTimer > m_watchdog_timer;

    QString m_app_dir;
    QString m_data_dir;
    QString m_logs_dir;
    QString m_model_name;

    data_oppai_config m_config;
    data_bot_battle_rules m_rules;

    int m_width = 39;
    int m_height = 32;
    int m_base_komi_x_2 = 0;
    int m_active_komi_x_2 = 0;
    bool m_board_initialized = false;

    bool m_is_ready = false;
    bool m_has_in_flight = false;
    pending_request m_in_flight;
    std::deque < pending_request > m_queue;

    QByteArray m_stdout_buffer;
    QElapsedTimer m_request_timer;
    QElapsedTimer m_warmup_timer;

    std::vector < move_record > m_history;
    std::deque < candidate_move > m_pending_candidates;
    int m_pending_candidate_team_id = 0;
    int m_pending_candidate_total = 0;
    double m_last_analyze_secs = 0.0;
};

#endif
