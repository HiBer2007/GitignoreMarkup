#include <QStringList>
#include <cstdio>

#include "gitignore_markup.h"

// 最小集成示例: parseLines / serialize 往返演示 (纯逻辑部分, 无 GUI)。
int main()
{
    const QString content =
        "# 构建产物\n"
        "#{ 常用规则\n"
        "build/\n"
        "*.log\n"
        "#}\n"
        "#> 由示例程序生成\n"
        "temp/\n";

    auto lines = GitIgnoreMarkup::parseLines(content);
    const QString roundtrip = GitIgnoreMarkup::serialize(lines);

    std::printf("parsed %lld lines\n", static_cast<long long>(lines.size()));
    std::printf("roundtrip equals input: %s\n",
        (roundtrip == content) ? "yes" : "no");
    return 0;
}