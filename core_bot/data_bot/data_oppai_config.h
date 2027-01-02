#ifndef DATA_OPPAI_CONFIG_H
#define DATA_OPPAI_CONFIG_H

#include <QByteArray>
#include <QMetaType>
#include <QString>

struct data_oppai_config
{
    QString oppai_cli_path;
    QString oppai_work_dir;
    QString model_config_path;

    QString device = "cuda:0";
    bool half = true;

    bool ponder = true;
    int max_ponder_time_secs = 60;

    int max_visits = 250;
    double max_time_secs = 0.0;
    bool use_battle_time_control = true;
    double hard_timeout_secs = 15.0;

    bool has_draw_contempt = false;
    double draw_contempt = 0.0;

    bool has_force_bot_komi = true;
    double force_bot_komi = -0.5;

    bool warmup = true;

    QString oppai_log_file = "oppai_cli_stderr.log";
    QString oppai_rust_log = "warn,oppai_zero=info";

    void load_from ( const QByteArray& file_data );
    void reset_defaults ();

    QString backend_label () const;
};

Q_DECLARE_METATYPE ( data_oppai_config )

#endif
