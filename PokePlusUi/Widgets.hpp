/*
 * This file is part of PokePlusUi, the shared look of the Poke*Plus apps.
 * Text helpers and components (Docs/Design/DESIGN-SPEC.md §3, §5).
 */

#ifndef POKEPLUSUI_WIDGETS_HPP
#define POKEPLUSUI_WIDGETS_HPP

#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QStringList>

class QBoxLayout;
class QVBoxLayout;
class QToolButton;

namespace PokePlus
{
    // --- Text ---

    // Page title (×1.4 bold) + one grey line, added to a layout. For dialogs: main windows use Frame's header row.
    void addHeader(QVBoxLayout *layout, const QString &title, const QString &intro = { });
    QFont titleFont(const QFont &base);
    // Word-wrapped rich text; links open in the browser.
    QLabel *paragraph(const QString &text, QWidget *parent = nullptr);
    // One line in muted, ×0.92 (not "small": a macro in the Windows headers).
    QLabel *note(const QString &text, QWidget *parent = nullptr);
    QFrame *line();
    // Opens links in the browser (rich-text label, in the accent).
    QLabel *link(const QString &url, const QString &text);
    // "Guide ↗" to a PokeGuidePlus page (URLs from the site's src/app-links.txt).
    QLabel *guideLink(const QString &url, const QString &text = { });
    // A row with a selectable value and a Copy button.
    QWidget *copyRow(QLabel *value, const QString &copyText = { });
    void copyToClipboard(const QString &text);

    // --- Components ---

    // Accent fill, onAccent bold text, radius 6, min height 28 (32 on dialogs). One per page; its text shows its state
    // ("Activate event" / "✓ Active — click to stop").
    class PrimaryButton : public QPushButton
    {
        Q_OBJECT
    public:
        explicit PrimaryButton(const QString &text, QWidget *parent = nullptr, bool onDialog = false);

    private:
        void restyle();
        bool onDialog_;
    };

    // Surface, 1 px border, radius 8, padding 14. For states and grouped facts, not for every block.
    class Card : public QFrame
    {
        Q_OBJECT
    public:
        explicit Card(QWidget *parent = nullptr);
        QVBoxLayout *body() const;

    private:
        void restyle();
        QVBoxLayout *body_;
    };

    enum class State
    {
        Ok,
        Warn,
        Fail
    };

    // White bold text on ok / warn / fail, fully rounded.
    class Pill : public QLabel
    {
        Q_OBJECT
    public:
        explicit Pill(State state, const QString &text, QWidget *parent = nullptr);
        void setState(State state, const QString &text);
        State state() const;

    protected:
        void changeEvent(QEvent *event) override;

    private:
        void restyle();
        State state_;
    };

    // A one-line status with a "Details" toggle; the details open by themselves only on a problem (Warn / Fail).
    class Details : public QWidget
    {
        Q_OBJECT
    public:
        explicit Details(QWidget *parent = nullptr);
        // Ok closes the details again unless the player opened them; Warn / Fail open them and colour the status.
        void setStatus(const QString &text, State state = State::Ok);
        // Where the app puts the details.
        QVBoxLayout *body() const;
        bool isOpen() const;
        void setOpen(bool open);
        QLabel *statusLabel() const;

    private:
        void restyle();
        QLabel *status_;
        QToolButton *toggle_;
        QWidget *panel_;
        QVBoxLayout *body_;
        State state_ = State::Ok;
        bool openedByPlayer_ = false;
    };

    // Accepts dropped files (and folders); shows a dashed frame.
    class DropZone : public QFrame
    {
        Q_OBJECT
    public:
        explicit DropZone(const QString &text, QWidget *parent = nullptr);
        void setText(const QString &text);

    signals:
        void dropped(const QStringList &paths);

    protected:
        void dragEnterEvent(QDragEnterEvent *event) override;
        void dragLeaveEvent(QDragLeaveEvent *event) override;
        void dropEvent(QDropEvent *event) override;

    private:
        void setHover(bool hover);
        QLabel *label_;
        bool hover_ = false;
    };

    // Sets a stylesheet only when it changed (palette events would otherwise loop).
    void setSheet(QWidget *widget, const QString &sheet);
    QString hex(const QColor &color);
}

#endif
