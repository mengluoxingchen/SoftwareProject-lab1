#include <QtTest>
#include <limits>

#include "domain/service_error.h"
#include "domain/split.h"

using ledger::SplitPart;
using Parts = QVector<SplitPart>;
using Cents = QVector<qint64>;

class SplitUnitTests : public QObject {
    Q_OBJECT

private slots:
    void calculateSplit_data();
    void calculateSplit();
};

void SplitUnitTests::calculateSplit_data() {
    QTest::addColumn<qint64>("total");
    QTest::addColumn<QString>("method");
    QTest::addColumn<Parts>("parts");
    QTest::addColumn<Cents>("expected");
    QTest::addColumn<QString>("errorField");

    const QString ok;
    const Cents invalid;
    const Parts two{{"a", ""}, {"b", ""}};
    QTest::newRow("equal-exact") << 9000LL << QString("equal") << two << Cents{4500, 4500} << ok;
    QTest::newRow("equal-tie-by-user-id")
        << 1LL << QString("equal") << Parts{{"b", ""}, {"a", ""}} << Cents{0, 1} << ok;
    QTest::newRow("ratio-decimal-largest-remainder")
        << 10000LL << QString("ratio") << Parts{{"a", "0.1"}, {"b", "0.2"}} << Cents{3333, 6667} << ok;
    QTest::newRow("ratio-max-weight")
        << 999999999999LL << QString("ratio") << Parts{{"a", "999999.9999"}, {"b", "999999.9999"}}
        << Cents{500000000000LL, 499999999999LL} << ok;
    QTest::newRow("fixed-zero-share")
        << 9000LL << QString("fixed") << Parts{{"a", "0"}, {"b", "90.00"}} << Cents{0, 9000} << ok;
    QTest::newRow("equal-max-total")
        << std::numeric_limits<qint64>::max() << QString("equal") << Parts{{"a", ""}}
        << Cents{std::numeric_limits<qint64>::max()} << ok;
    Parts thousand;
    Cents thousandExpected;
    for (int i = 0; i < 1000; ++i) {
        thousand.append(SplitPart{QString::number(i), {}});
        thousandExpected.append(1);
    }
    QTest::newRow("equal-1000-members")
        << 1000LL << QString("equal") << thousand << thousandExpected << ok;
    thousand.append(SplitPart{"1000", ""});
    QTest::newRow("reject-1001-members")
        << 1000LL << QString("equal") << thousand << invalid << QString("splits");
    QTest::newRow("reject-zero-total") << 0LL << QString("equal") << two << invalid << QString("amount");
    QTest::newRow("reject-empty-list") << 1LL << QString("equal") << Parts{} << invalid << QString("splits");
    QTest::newRow("reject-unknown-method")
        << 1LL << QString("custom") << two << invalid << QString("split_method");
    QTest::newRow("reject-duplicate-member")
        << 1LL << QString("equal") << Parts{{"a", ""}, {"a", ""}} << invalid << QString("splits");
    QTest::newRow("reject-empty-member")
        << 1LL << QString("equal") << Parts{{"", ""}} << invalid << QString("splits");
    QTest::newRow("reject-zero-ratio")
        << 1LL << QString("ratio") << Parts{{"a", "0"}} << invalid << QString("splits");
    QTest::newRow("reject-invalid-ratio")
        << 1LL << QString("ratio") << Parts{{"a", "1.00001"}} << invalid << QString("splits");
    QTest::newRow("reject-fixed-total-mismatch")
        << 9000LL << QString("fixed") << Parts{{"a", "30"}, {"b", "59.99"}} << invalid << QString("splits");
}

void SplitUnitTests::calculateSplit() {
    QFETCH(qint64, total);
    QFETCH(QString, method);
    QFETCH(Parts, parts);
    QFETCH(Cents, expected);
    QFETCH(QString, errorField);

    if (!errorField.isEmpty()) {
        try {
            static_cast<void>(ledger::calculateSplit(total, method, parts));
        } catch (const ledger::ServiceError& error) {
            QCOMPARE(error.code(), QStringLiteral("validation"));
            QCOMPARE(error.field(), errorField);
            return;
        }
        QFAIL("Expected a validation error.");
    }

    const auto actual = ledger::calculateSplit(total, method, parts);
    QCOMPARE(actual.size(), expected.size());
    qint64 sum = 0;
    for (qsizetype index = 0; index < actual.size(); ++index) {
        QCOMPARE(actual[index].user_id, parts[index].user_id);
        QCOMPARE(actual[index].amount, expected[index]);
        sum += actual[index].amount;
    }
    QCOMPARE(sum, total);
}

QTEST_APPLESS_MAIN(SplitUnitTests)
#include "split_unit_tests.moc"
