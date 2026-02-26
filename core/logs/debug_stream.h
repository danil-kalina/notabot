
#ifndef DEBUG_STREAM_H
#define DEBUG_STREAM_H

#include <QObject>
#include <QFile>
#include <QTextStream>

class debug_stream : public QObject
{
	Q_OBJECT

public:
    debug_stream ();
    ~debug_stream ();

    void initialize ( const QString& log_path );
    void print ( const QString& message, const QString& debug = QString () );

signals:
    void on_message ( const QString& message );

private:
    QTextStream* m_file;
    QTextStream* m_std;

    QFile* m_log;
};

#endif
