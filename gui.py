#!/usr/bin/env python3
import gi

gi.require_version("Gtk", "4.0")
from gi.repository import Gtk


def sum_array(values):
    return sum(values)


class ArrayWindow(Gtk.ApplicationWindow):
    def __init__(self, app):
        super().__init__(application=app, title="arrayVisualizer")
        self.set_default_size(420, 360)

        self.values = [1, 2, 3, 4, 5]

        root = Gtk.Box(orientation=Gtk.Orientation.VERTICAL, spacing=12)
        root.set_margin_top(16)
        root.set_margin_bottom(16)
        root.set_margin_start(16)
        root.set_margin_end(16)
        self.set_child(root)

        title = Gtk.Label(label="arrayVisualizer")
        title.add_css_class("title-1")
        title.set_halign(Gtk.Align.START)
        root.append(title)

        self.count_label = Gtk.Label()
        self.count_label.set_halign(Gtk.Align.START)
        root.append(self.count_label)

        frame = Gtk.Frame(label="Array elements")
        root.append(frame)

        scrolled = Gtk.ScrolledWindow(vexpand=True)
        frame.set_child(scrolled)

        self.list_box = Gtk.ListBox()
        self.list_box.set_selection_mode(Gtk.SelectionMode.NONE)
        scrolled.set_child(self.list_box)

        self.sum_label = Gtk.Label()
        self.sum_label.set_halign(Gtk.Align.START)
        root.append(self.sum_label)

        entry_row = Gtk.Box(orientation=Gtk.Orientation.HORIZONTAL, spacing=8)
        root.append(entry_row)

        self.entry = Gtk.Entry()
        self.entry.set_placeholder_text("New element (integer)")
        self.entry.set_hexpand(True)
        self.entry.connect("activate", self.on_add)
        entry_row.append(self.entry)

        add_button = Gtk.Button(label="Add element")
        add_button.connect("clicked", self.on_add)
        entry_row.append(add_button)

        self.status = Gtk.Label(label="")
        self.status.set_halign(Gtk.Align.START)
        root.append(self.status)

        self.refresh()

    def refresh(self):
        self.count_label.set_text(f"The array has {len(self.values)} elements")
        self.sum_label.set_text(f"The sum of the array elements is: {sum_array(self.values)}")

        child = self.list_box.get_first_child()
        while child is not None:
            next_child = child.get_next_sibling()
            self.list_box.remove(child)
            child = next_child

        for i, value in enumerate(self.values):
            row = Gtk.Label(label=f"Element {i}: {value}")
            row.set_halign(Gtk.Align.START)
            row.set_margin_top(4)
            row.set_margin_bottom(4)
            row.set_margin_start(8)
            row.set_margin_end(8)
            self.list_box.append(row)

    def on_add(self, _widget):
        text = self.entry.get_text().strip()
        if not text:
            self.status.set_text("Enter a value to add.")
            return
        try:
            value = int(text, 10)
        except ValueError:
            self.status.set_text("Please enter a valid integer.")
            return
        if value < 0 or value > 0xFFFFFFFF:
            self.status.set_text("Value must be a 32-bit unsigned integer.")
            return
        self.values.append(value)
        self.entry.set_text("")
        self.status.set_text(f"Added {value}.")
        self.refresh()


class App(Gtk.Application):
    def __init__(self):
        super().__init__(application_id="com.example.arrayVisualizer")

    def do_activate(self, *_args):
        win = self.props.active_window
        if not win:
            win = ArrayWindow(self)
        win.present()


def main():
    app = App()
    app.run(None)


if __name__ == "__main__":
    main()
