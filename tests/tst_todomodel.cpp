#include <QSignalSpy>
#include <QTest>

#include "todomodel.h"

class TestTodoModel : public QObject
{
    Q_OBJECT

private slots:
    void add_data();
    void add();
    void removeIgnoresBadRows();
    void toggleIgnoresBadRows();
    void toggleEmitsDataChanged();

private:
    static QString titleAt(const TodoModel &model, int row)
    {
        return model.data(model.index(row), TodoModel::TitleRole).toString();
    }
};

void TestTodoModel::add_data()
{
    QTest::addColumn<QString>("input");
    QTest::addColumn<bool>("accepted");
    QTest::addColumn<QString>("stored");

    QTest::newRow("plain")         << "milk"     << true  << "milk";
    QTest::newRow("spaces around") << "  milk  " << true  << "milk";
    QTest::newRow("tab and newline") << "\tmilk\n" << true << "milk";
    QTest::newRow("empty")         << ""         << false << "";
    QTest::newRow("only spaces")   << "   "      << false << "";
}

void TestTodoModel::add()
{
    QFETCH(QString, input);
    QFETCH(bool, accepted);
    QFETCH(QString, stored);

    TodoModel model;
    QCOMPARE(model.add(input), accepted);
    QCOMPARE(model.rowCount(), accepted ? 1 : 0);
    if (accepted)
        QCOMPARE(titleAt(model, 0), stored);
}

void TestTodoModel::removeIgnoresBadRows()
{
    TodoModel model;
    model.add("milk");

    model.remove(-1);
    model.remove(1);
    QCOMPARE(model.rowCount(), 1);

    model.remove(0);
    QCOMPARE(model.rowCount(), 0);
}

void TestTodoModel::toggleIgnoresBadRows()
{
    TodoModel model;
    model.add("milk");
    QSignalSpy spy(&model, &TodoModel::dataChanged);

    model.toggle(-1);
    model.toggle(1);
    QCOMPARE(spy.count(), 0);
}

void TestTodoModel::toggleEmitsDataChanged()
{
    TodoModel model;
    model.add("milk");
    QSignalSpy spy(&model, &TodoModel::dataChanged);

    model.toggle(0);

    QCOMPARE(spy.count(), 1);
    const QModelIndex changed = spy.at(0).at(0).toModelIndex();
    QCOMPARE(changed.row(), 0);
    QCOMPARE(model.data(model.index(0), TodoModel::DoneRole).toBool(), true);
}

QTEST_MAIN(TestTodoModel)
#include "tst_todomodel.moc"
