#include "helpers.h"
#include "ui.h"
#include <algorithm>

int main()
{
  // clang-format off
    constexpr auto commands = init(
        Box {
            {{.size {40, 50}, .padding {4, 4}}},
            Box {
                {{.size {70, 60}, .padding {4, 4}}}, 
                Button {{.size {20, 10}, .padding {4, 4}}},
                Button {{.size {20, 10}, .padding {4, 4}}},
                Button {{.size {20, 10}, .padding {4, 4}}},
            },
            Button {{.size {370, 10}, .padding {4, 4}}},
        }
    );
  // clang-format on

  std::ranges::for_each(commands.items, [](const auto &command) {
    std::visit([](const auto &arg) { std::cout << arg << "\n"; }, command);
  });
}
