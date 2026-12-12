import QtQuick
import QtTest
import TodoApp

TestCase {
    name: "TodoModelFromQml"

    TodoModel {
        id: model
    }

    function test_addTrims() {
        verify(model.add("  milk  "))
        compare(model.rowCount(), 1)
        compare(model.data(model.index(0, 0), TodoModel.TitleRole), "milk")
    }
}
