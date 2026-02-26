
#ifndef SINGLETON_H
#define SINGLETON_H

template <typename T>
class singleton
{
public:
    static T* instance ()
    {
        if ( !m_instance )
            m_instance = new T;

        return m_instance;
    }

    static void destroy_instance ()
    {
        if ( !m_instance )
            return;

        delete m_instance;
        m_instance = 0;
    }

    static bool is_destroyed ()
    {
        return m_instance == 0;
    }

protected:
    singleton () {}
    virtual ~singleton () {}

private:
    static T* m_instance;

    singleton ( const singleton & ) {}

};

template <typename T>
T* singleton<T>::m_instance = 0;

#endif
