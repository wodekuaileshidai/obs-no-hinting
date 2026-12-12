#include <cstdint>

#include <QApplication>
#include <QEvent>
#include <QFont>
#include <QObject>
#include <QTimerEvent>
#include <QWidget>

namespace {

class NoHintingFilter : public QObject {
public:
    explicit NoHintingFilter(QObject *parent = nullptr) : QObject(parent) {
        m_timer0 = startTimer(0);
        m_timer800 = startTimer(800);
    }

    void applyToAppAndWidgets() {
        if (m_updating || !qApp) {
            return;
        }
        m_updating = true;

        QFont appFont = QApplication::font();
        if (appFont.hintingPreference() != QFont::PreferNoHinting) {
            appFont.setHintingPreference(QFont::PreferNoHinting);
            QApplication::setFont(appFont);
        }

        const auto widgets = QApplication::allWidgets();
        for (QWidget *w : widgets) {
            applyToWidget(w);
        }

        m_updating = false;
    }

protected:
    void timerEvent(QTimerEvent *event) override {
        if (!event) {
            return;
        }
        const int id = event->timerId();
        if (id == m_timer0) {
            killTimer(m_timer0);
            m_timer0 = 0;
            applyToAppAndWidgets();
        } else if (id == m_timer800) {
            killTimer(m_timer800);
            m_timer800 = 0;
            applyToAppAndWidgets();
        }
    }

    bool eventFilter(QObject *obj, QEvent *event) override {
        if (!m_updating && obj && event) {
            const QEvent::Type t = event->type();
            if (t == QEvent::Polish || t == QEvent::StyleChange || t == QEvent::Show) {
                if (obj->isWidgetType()) {
                    m_updating = true;
                    applyToWidget(static_cast<QWidget *>(obj));
                    m_updating = false;
                }
            } else if (t == QEvent::ApplicationFontChange) {
                applyToAppAndWidgets();
            }
        }
        return QObject::eventFilter(obj, event);
    }

private:
    static void applyToWidget(QWidget *w) {
        if (!w) {
            return;
        }
        QFont f = w->font();
        if (f.hintingPreference() != QFont::PreferNoHinting) {
            f.setHintingPreference(QFont::PreferNoHinting);
            w->setFont(f);
        }
    }

    bool m_updating = false;
    int m_timer0 = 0;
    int m_timer800 = 0;
};

NoHintingFilter *g_filter = nullptr;

} // namespace

extern "C" {

__declspec(dllexport) uint32_t obs_module_ver(void) {
    // LIBOBS_API_VER compatible with OBS 30-33+
    return (30u << 24) | (0u << 16) | 0u;
}

__declspec(dllexport) void obs_module_set_pointer(void *module) {
    (void)module;
}

__declspec(dllexport) const char *obs_module_name(void) {
    return "No-Hinting Smooth Font";
}

__declspec(dllexport) const char *obs_module_description(void) {
    return "Applies QFont::PreferNoHinting across OBS Qt widgets for smoother CJK rendering on high-DPI Windows.";
}

__declspec(dllexport) bool obs_module_load(void) {
    if (!qApp) {
        return true;
    }

    if (!g_filter) {
        g_filter = new NoHintingFilter();
        qApp->installEventFilter(g_filter);
        g_filter->applyToAppAndWidgets();
    }

    return true;
}

__declspec(dllexport) void obs_module_unload(void) {
    if (g_filter) {
        if (qApp) {
            qApp->removeEventFilter(g_filter);
        }
        delete g_filter;
        g_filter = nullptr;
    }
}

} // extern "C"
