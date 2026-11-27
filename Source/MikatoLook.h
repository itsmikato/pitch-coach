#pragma once

// The look both Mikato plugins share (Symbios, Pitch Coach): one dark ground, panels on it, and every
// control drawn the way their logos are: a dark track, a thick rounded line in the section's colour
// on it, and a lighter round handle where the value is. The name and the mark show when the window
// opens and then make room. This file is the same in both projects.

#include <juce_gui_basics/juce_gui_basics.h>

namespace mikato
{
    // ---------------------------------------------------------------- colours
    inline const juce::Colour ground { 0xff17171a }, panel { 0xff24252b }, well { 0xff1d1e23 },
                              track { 0xff242e38 }, line { 0xff30333c },
                              text { 0xfff2f0ec }, dim { 0xff9a9aa6 };
    inline const juce::Colour orange { 0xffe8a33d }, red { 0xffd9483b }, teal { 0xff3fa7a3 },
                              blue { 0xff4a7fc1 }, purple { 0xff9b6bc4 }, green { 0xff3dd684 };

    // a colour's handle: the same colour, lighter (the dot on a knob, the end of the line in the logos)
    inline juce::Colour handle (juce::Colour c) { return c.interpolatedWith (juce::Colours::white, 0.38f); }

    constexpr float corner = 10.0f;      // panels

    inline juce::Font font (float size, bool bold = false)
    {
        return juce::Font (juce::FontOptions (size, bold ? juce::Font::bold : juce::Font::plain));
    }

    // ---------------------------------------------------------------- pieces
    inline juce::PathStrokeType stroke (float w)
    {
        return juce::PathStrokeType (w, juce::PathStrokeType::curved, juce::PathStrokeType::rounded);
    }

    // A knob as the logo draws it: a ring open at the bottom, filled up to `value` (0..1), a handle at the end.
    inline void drawRing (juce::Graphics& g, juce::Rectangle<float> box, float value, juce::Colour colour, float weight)
    {
        const float r = juce::jmin (box.getWidth(), box.getHeight()) * 0.5f - weight * 0.65f;
        const auto c = box.getCentre();
        const float a0 = juce::MathConstants<float>::pi * 1.25f, a1 = juce::MathConstants<float>::pi * 2.75f;
        const float a = a0 + (a1 - a0) * juce::jlimit (0.0f, 1.0f, value);

        juce::Path back;
        back.addCentredArc (c.x, c.y, r, r, 0.0f, a0, a1, true);
        g.setColour (track);
        g.strokePath (back, stroke (weight));

        if (value > 0.0f)
        {
            juce::Path fill;
            fill.addCentredArc (c.x, c.y, r, r, 0.0f, a0, a, true);
            g.setColour (colour);
            g.strokePath (fill, stroke (weight));
        }

        const float hx = c.x + r * std::sin (a), hy = c.y - r * std::cos (a), hr = weight * 0.95f;
        g.setColour (handle (colour));
        g.fillEllipse (hx - hr, hy - hr, hr * 2.0f, hr * 2.0f);
    }

    inline void drawPanel (juce::Graphics& g, juce::Rectangle<float> r, juce::Colour fill = panel)
    {
        g.setColour (fill);
        g.fillRoundedRectangle (r, corner);
    }

    // A panel's title: a handle in the panel's colour, then the name in small capitals.
    inline void drawPanelTitle (juce::Graphics& g, juce::Rectangle<float> r, const juce::String& title, juce::Colour colour)
    {
        const float d = 8.0f;
        g.setColour (handle (colour));
        g.fillEllipse (r.getX(), r.getCentreY() - d * 0.5f, d, d);
        g.setColour (dim);
        g.setFont (font (12.0f, true));
        g.drawText (title.toUpperCase(), r.withTrimmedLeft (d + 7.0f), juce::Justification::centredLeft);
    }

    // The two marks, small: Symbios is three rings, Pitch Coach a voice landing on its note.
    inline void drawSymbiosMark (juce::Graphics& g, juce::Rectangle<float> box)
    {
        const float s = juce::jmin (box.getWidth(), box.getHeight()), w = s * 0.085f, d = s * 0.56f;
        const auto c = box.getCentre();
        auto ring = [&] (float dx, float dy, float value, juce::Colour col)
        {
            drawRing (g, juce::Rectangle<float> (d, d).withCentre ({ c.x + dx * s, c.y + dy * s }), value, col, w);
        };
        ring (0.0f, -0.20f, 0.62f, orange);
        ring (-0.22f, 0.19f, 0.36f, red);
        ring (0.22f, 0.19f, 0.80f, teal);
    }

    inline void drawPitchCoachMark (juce::Graphics& g, juce::Rectangle<float> box)
    {
        const float s = juce::jmin (box.getWidth(), box.getHeight()), w = s * 0.085f;
        const auto b = juce::Rectangle<float> (s, s).withCentre (box.getCentre());
        auto p = [&] (float x, float y) { return juce::Point<float> (b.getX() + x * s, b.getY() + y * s); };
        const float ty = 0.56f;

        juce::Path note;                                   // the note to hit
        note.startNewSubPath (p (0.16f, ty));
        note.lineTo (p (0.94f, ty));
        g.setColour (track);
        g.strokePath (note, stroke (w));

        juce::Path hold, over, rise;                       // the voice: off, swinging over, on the note
        hold.startNewSubPath (p (0.64f, ty));
        hold.lineTo (p (0.88f, ty));
        over.startNewSubPath (p (0.26f, 0.38f));
        over.cubicTo (p (0.32f, 0.14f), p (0.45f, 0.17f), p (0.50f, 0.38f));
        over.cubicTo (p (0.54f, 0.52f), p (0.57f, ty), p (0.64f, ty));
        rise.startNewSubPath (p (0.05f, 0.90f));
        rise.cubicTo (p (0.16f, 0.90f), p (0.20f, 0.62f), p (0.26f, 0.38f));
        g.setColour (green);          g.strokePath (hold, stroke (w));
        g.setColour (orange);         g.strokePath (over, stroke (w));
        g.setColour (red);            g.strokePath (rise, stroke (w));

        const auto h = p (0.88f, ty);
        const float hr = w * 0.95f;
        g.setColour (handle (green));
        g.fillEllipse (h.x - hr, h.y - hr, hr * 2.0f, hr * 2.0f);
    }

    // ---------------------------------------------------------------- opening
    // The mark and the name come up over the whole window when the plugin opens, stay a moment and fade:
    // the window itself carries no name. Lets clicks through, so nothing has to be waited for.
    class Splash : public juce::Component, private juce::Timer
    {
    public:
        using Mark = void (*) (juce::Graphics&, juce::Rectangle<float>);

        Splash (juce::String pluginName, Mark drawMark) : name (std::move (pluginName)), mark (drawMark)
        {
            setInterceptsMouseClicks (false, false);
            startTimerHz (60);
        }

        void finish()                     // gone at once (an offline snapshot of the window)
        {
            stopTimer();
            setVisible (false);
        }

        void paint (juce::Graphics& g) override
        {
            const float a = alpha();
            g.fillAll (ground.withAlpha (a));
            g.setOpacity (a);
            g.beginTransparencyLayer (a);
            const float size = juce::jlimit (72.0f, 150.0f, (float) juce::jmin (getWidth(), getHeight()) * 0.26f);
            auto box = getLocalBounds().toFloat().withSizeKeepingCentre (size, size).translated (0.0f, -size * 0.22f);
            mark (g, box);
            g.setColour (text);
            g.setFont (font (size * 0.24f, true));
            g.drawText (name, getLocalBounds().toFloat().withY (box.getBottom() + size * 0.10f).withHeight (size * 0.34f),
                        juce::Justification::centred);
            g.endTransparencyLayer();
        }

    private:
        static constexpr int holdMs = 900, fadeMs = 450;

        float alpha() const
        {
            const int t = (int) (juce::Time::getMillisecondCounter() - start);
            return t <= holdMs ? 1.0f : juce::jlimit (0.0f, 1.0f, 1.0f - (float) (t - holdMs) / (float) fadeMs);
        }

        void timerCallback() override
        {
            if (alpha() <= 0.0f) finish();
            else repaint();
        }

        juce::String name;
        Mark mark;
        juce::uint32 start = juce::Time::getMillisecondCounter();
    };

    // ---------------------------------------------------------------- the controls
    class Look : public juce::LookAndFeel_V4
    {
    public:
        Look()
        {
            setColour (juce::ResizableWindow::backgroundColourId, ground);
            setColour (juce::Label::textColourId, text);
            setColour (juce::Slider::textBoxTextColourId, dim);
            setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
            setColour (juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
            setColour (juce::Slider::textBoxHighlightColourId, track.brighter (0.3f));
            setColour (juce::Slider::rotarySliderFillColourId, teal);
            setColour (juce::Slider::trackColourId, teal);
            setColour (juce::ComboBox::backgroundColourId, track);
            setColour (juce::ComboBox::outlineColourId, juce::Colours::transparentBlack);
            setColour (juce::ComboBox::textColourId, text);
            setColour (juce::ComboBox::arrowColourId, dim);
            setColour (juce::PopupMenu::backgroundColourId, panel);
            setColour (juce::PopupMenu::textColourId, text);
            setColour (juce::PopupMenu::highlightedBackgroundColourId, track.brighter (0.25f));
            setColour (juce::PopupMenu::highlightedTextColourId, text);
            setColour (juce::TextButton::buttonColourId, track);
            setColour (juce::TextButton::buttonOnColourId, track.brighter (0.25f));
            setColour (juce::TextButton::textColourOffId, text);
            setColour (juce::TextButton::textColourOnId, text);
            setColour (juce::ToggleButton::textColourId, text);
            setColour (juce::ToggleButton::tickColourId, green);
            setColour (juce::TextEditor::backgroundColourId, track);
            setColour (juce::TextEditor::outlineColourId, juce::Colours::transparentBlack);
            setColour (juce::TextEditor::focusedOutlineColourId, juce::Colours::transparentBlack);
            setColour (juce::TextEditor::textColourId, text);
            setColour (juce::AlertWindow::backgroundColourId, panel);
            setColour (juce::AlertWindow::textColourId, text);
            setColour (juce::AlertWindow::outlineColourId, line);
        }

        void drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float, float, juce::Slider& s) override
        {
            const auto box = juce::Rectangle<int> (x, y, w, h).toFloat().reduced (3.0f);
            const float size = juce::jmin (box.getWidth(), box.getHeight());
            drawRing (g, box.withSizeKeepingCentre (size, size), pos,
                      s.findColour (juce::Slider::rotarySliderFillColourId).withMultipliedAlpha (s.isEnabled() ? 1.0f : 0.4f),
                      juce::jlimit (4.0f, 9.0f, size * 0.13f));
        }

        void drawLinearSlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float, float,
                               juce::Slider::SliderStyle style, juce::Slider& s) override
        {
            if (style != juce::Slider::LinearHorizontal)
            {
                LookAndFeel_V4::drawLinearSlider (g, x, y, w, h, pos, 0.0f, 0.0f, style, s);
                return;
            }
            const float weight = 6.0f, cy = (float) y + (float) h * 0.5f, x0 = (float) x + weight, x1 = (float) (x + w) - weight;
            const float px = juce::jlimit (x0, x1, pos);
            const auto colour = s.findColour (juce::Slider::trackColourId);
            juce::Path back, fill;
            back.startNewSubPath (x0, cy); back.lineTo (x1, cy);
            fill.startNewSubPath (x0, cy); fill.lineTo (px, cy);
            g.setColour (track.brighter (0.12f));
            g.strokePath (back, stroke (weight));
            g.setColour (colour);
            g.strokePath (fill, stroke (weight));
            g.setColour (handle (colour));
            g.fillEllipse (px - weight, cy - weight, weight * 2.0f, weight * 2.0f);
        }

        int getSliderThumbRadius (juce::Slider&) override { return 6; }

        juce::Label* createSliderTextBox (juce::Slider& s) override
        {
            auto* l = LookAndFeel_V4::createSliderTextBox (s);
            l->setFont (font (12.0f));
            return l;
        }

        void drawComboBox (juce::Graphics& g, int w, int h, bool, int, int, int, int, juce::ComboBox& box) override
        {
            const auto r = juce::Rectangle<int> (w, h).toFloat();
            g.setColour (box.findColour (juce::ComboBox::backgroundColourId).brighter (box.isMouseOver (true) ? 0.12f : 0.0f));
            g.fillRoundedRectangle (r, juce::jmin (corner, (float) h * 0.5f));
            const float cx = (float) w - 13.0f, cy = (float) h * 0.5f + 1.0f;
            juce::Path chevron;
            chevron.startNewSubPath (cx - 4.0f, cy - 2.5f);
            chevron.lineTo (cx, cy + 1.5f);
            chevron.lineTo (cx + 4.0f, cy - 2.5f);
            g.setColour (box.findColour (juce::ComboBox::arrowColourId));
            g.strokePath (chevron, stroke (1.8f));
        }

        juce::Font getComboBoxFont (juce::ComboBox&) override { return font (13.0f); }
        juce::Font getPopupMenuFont() override { return font (13.5f); }

        void positionComboBoxText (juce::ComboBox& box, juce::Label& label) override
        {
            label.setBounds (9, 0, box.getWidth() - 28, box.getHeight());
            label.setFont (getComboBoxFont (box));
        }

        void drawPopupMenuBackground (juce::Graphics& g, int w, int h) override
        {
            g.fillAll (findColour (juce::PopupMenu::backgroundColourId));
            g.setColour (line);
            g.drawRect (0, 0, w, h);
        }

        void drawButtonBackground (juce::Graphics& g, juce::Button& b, const juce::Colour& c, bool over, bool down) override
        {
            const auto r = b.getLocalBounds().toFloat();
            g.setColour (c.brighter (down ? 0.25f : over ? 0.12f : 0.0f));
            g.fillRoundedRectangle (r, juce::jmin (corner, r.getHeight() * 0.5f));
        }

        juce::Font getTextButtonFont (juce::TextButton&, int) override { return font (13.0f); }

        // a switch is a handle: lit in its colour when on, a dark ring when off
        void drawToggleButton (juce::Graphics& g, juce::ToggleButton& b, bool over, bool) override
        {
            const auto r = b.getLocalBounds().toFloat();
            const float d = 12.0f, cy = r.getCentreY();
            const auto colour = b.findColour (juce::ToggleButton::tickColourId);
            if (b.getToggleState())
            {
                g.setColour (handle (colour));
                g.fillEllipse (r.getX() + 2.0f, cy - d * 0.5f, d, d);
            }
            else
            {
                g.setColour (track.brighter (over ? 0.5f : 0.3f));
                g.drawEllipse (r.getX() + 3.5f, cy - d * 0.5f + 1.5f, d - 3.0f, d - 3.0f, 3.0f);
            }
            g.setColour (b.findColour (juce::ToggleButton::textColourId).withMultipliedAlpha (b.getToggleState() ? 1.0f : 0.7f));
            g.setFont (font (13.0f));
            g.drawText (b.getButtonText(), r.withTrimmedLeft (d + 9.0f), juce::Justification::centredLeft);
        }
    };
}
