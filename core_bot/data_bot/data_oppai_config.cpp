#include "data_oppai_config.h"

#include <QStringList>

namespace
{

bool parse_bool_value ( const QString& raw, bool& out )
{
    const QString s = raw.trimmed ().toLower ();

    if ( s == "true" || s == "1" || s == "yes" || s == "on" )
    {
        out = true;
        return true;
    }

    if ( s == "false" || s == "0" || s == "no" || s == "off" )
    {
        out = false;
        return true;
    }

    return false;
}

bool is_none_value ( const QString& raw )
{
    const QString s = raw.trimmed ().toLower ();
    return s.isEmpty () || s == "none" || s == "null";
}

QString strip_quotes ( const QString& raw )
{
    QString s = raw.trimmed ();
    if ( s.size () >= 2 && s.startsWith ( '"' ) && s.endsWith ( '"' ) )
        return s.mid ( 1, s.size () - 2 );
    return s;
}

} // namespace

void data_oppai_config::reset_defaults ()
{
    *this = data_oppai_config ();
}

void data_oppai_config::load_from ( const QByteArray& file_data )
{
    reset_defaults ();

    QString text = QString::fromUtf8 ( file_data );
    text.replace ( "\r\n", "\n" );
    text.replace ( '\r', '\n' );

    const QStringList lines = text.split ( '\n' );

    for ( const QString& raw_line : lines )
    {
        int hash_pos = raw_line.indexOf ( '#' );
        QString line = ( hash_pos >= 0 ? raw_line.left ( hash_pos ) : raw_line ).trimmed ();

        if ( line.isEmpty () )
            continue;

        int eq_pos = line.indexOf ( '=' );
        if ( eq_pos <= 0 )
            continue;

        const QString key = line.left ( eq_pos ).trimmed ().toLower ();
        const QString val = strip_quotes ( line.mid ( eq_pos + 1 ) );

        if ( key == "oppaiclipath" )
        {
            oppai_cli_path = is_none_value ( val ) ? QString () : val;
        }
        else if ( key == "oppaiworkdir" )
        {
            oppai_work_dir = is_none_value ( val ) ? QString () : val;
        }
        else if ( key == "modelconfig" )
        {
            model_config_path = is_none_value ( val ) ? QString () : val;
        }
        else if ( key == "device" )
        {
            if ( !val.isEmpty () )
                device = val;
        }
        else if ( key == "half" )
        {
            parse_bool_value ( val, half );
        }
        else if ( key == "ponder" )
        {
            parse_bool_value ( val, ponder );
        }
        else if ( key == "maxpondertimesec" )
        {
            bool ok = false;
            double v = val.toDouble ( &ok );
            if ( ok && v >= 1.0 )
                max_ponder_time_secs = qRound ( v );
        }
        else if ( key == "maxvisits" )
        {
            if ( is_none_value ( val ) )
            {
                max_visits = 0;
            }
            else
            {
                bool ok = false;
                int v = val.toInt ( &ok );
                if ( ok )
                    max_visits = v > 0 ? v : 0;
            }
        }
        else if ( key == "maxtimesec" )
        {
            if ( is_none_value ( val ) )
            {
                max_time_secs = 0.0;
            }
            else
            {
                bool ok = false;
                double v = val.toDouble ( &ok );
                if ( ok )
                    max_time_secs = v > 0.0 ? v : 0.0;
            }
        }
        else if ( key == "usebattletimecontrol" )
        {
            parse_bool_value ( val, use_battle_time_control );
        }
        else if ( key == "hardtimeoutsec" )
        {
            if ( is_none_value ( val ) )
            {
                hard_timeout_secs = 0.0;
            }
            else
            {
                bool ok = false;
                double v = val.toDouble ( &ok );
                if ( ok )
                    hard_timeout_secs = v > 0.5 ? v : 0.0;
            }
        }
        else if ( key == "drawcontempt" )
        {
            if ( is_none_value ( val ) )
            {
                has_draw_contempt = false;
                draw_contempt = 0.0;
            }
            else
            {
                bool ok = false;
                double v = val.toDouble ( &ok );
                if ( ok )
                {
                    has_draw_contempt = true;
                    draw_contempt = v;
                }
            }
        }
        else if ( key == "forcebotkomi" )
        {
            if ( is_none_value ( val ) )
            {
                has_force_bot_komi = false;
                force_bot_komi = 0.0;
            }
            else
            {
                bool ok = false;
                double v = val.toDouble ( &ok );
                if ( ok )
                {
                    has_force_bot_komi = true;
                    force_bot_komi = v;
                }
            }
        }
        else if ( key == "warmup" )
        {
            parse_bool_value ( val, warmup );
        }
        else if ( key == "oppailogfile" )
        {
            if ( !val.isEmpty () )
                oppai_log_file = val;
        }
        else if ( key == "oppairustlog" )
        {
            if ( !val.isEmpty () )
                oppai_rust_log = val;
        }
    }
}

QString data_oppai_config::backend_label () const
{
    QString dev = device;
    int colon = dev.indexOf ( ':' );
    if ( colon > 0 )
        dev = dev.left ( colon );
    dev = dev.toUpper ();

    return QString ( "%1-%2" ).arg ( dev, half ? "FP16" : "FP32" );
}
