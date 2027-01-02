#ifndef BOT_ENGINE_BACKEND_H
#define BOT_ENGINE_BACKEND_H

#include <QObject>
#include <QString>

struct data_bot_battle_rules;
struct data_bot_start_position;
struct data_bot_dot;

class bot_engine_backend : public QObject
{
    Q_OBJECT

public:
    explicit bot_engine_backend ( QObject* parent = nullptr )
        : QObject ( parent )
    {
    }

    virtual ~bot_engine_backend () override = default;

    virtual void start_engine ( const QString& model_name, const QString& model_file_path ) = 0;
    virtual void stop_engine () = 0;

    virtual bool needs_restart_on_board_size ( int width, int height ) = 0;
    virtual void apply_default_board_size ( int width, int height )
    {
        Q_UNUSED ( width );
        Q_UNUSED ( height );
    }

    virtual void set_battle_rules ( const data_bot_battle_rules& battle_rules ) = 0;
    virtual void set_start_position ( const data_bot_start_position& start_position ) = 0;
    virtual void show_board () = 0;
    virtual void set_move ( const data_bot_dot& dot ) = 0;
    virtual void gen_move ( const data_bot_dot& dot ) = 0;
    virtual void undo () = 0;

    virtual void stop_game ()
    {
    }

signals:
    void on_ready_changed ( bool ready );
    void on_info_changed ( const QString& info );

    void on_move_generated ( int x, int y );
    void on_resign_generated ();
    void on_ground_generated ();

    void on_error ();
};

#endif
