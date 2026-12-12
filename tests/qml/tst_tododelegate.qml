import QtQuick
import QtTest
import TodoApp

// TestCase itself is invisible, so items created inside it get no mouse
// clicks. The delegate is created in this visible root Item instead.
Item {
    id: root

    width: 400
    height: 100

    Component {
        id: delegateComponent

        TodoDelegate {
            width: root.width
        }
    }

    SignalSpy {
        id: spy
    }

    TestCase {
        name: "TodoDelegate"
        when: windowShown

        function createDelegate(done) {
            const delegate = createTemporaryObject(delegateComponent, root,
                                                   { index: 0, title: "milk", done: done })
            verify(delegate)
            // RowLayout places its children in a polish pass, wait for it before clicking
            verify(waitForPolish(delegate))
            return delegate
        }

        function test_checkboxEmitsToggled() {
            const delegate = createDelegate(false)
            spy.target = delegate
            spy.signalName = "toggled"
            spy.clear()

            mouseClick(findChild(delegate, "doneBox"))
            compare(spy.count, 1)
        }

        function test_deleteEmitsRemoved() {
            const delegate = createDelegate(false)
            spy.target = delegate
            spy.signalName = "removed"
            spy.clear()

            mouseClick(findChild(delegate, "deleteButton"))
            compare(spy.count, 1)
        }

        function test_doneSetsStrikeout() {
            compare(findChild(createDelegate(false), "titleLabel").font.strikeout, false)
            compare(findChild(createDelegate(true), "titleLabel").font.strikeout, true)
        }
    }
}
