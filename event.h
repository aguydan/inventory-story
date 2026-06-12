#include <SDL3/SDL_events.h>
#include <unordered_map>
#include <vector>

enum class Event
{
  Click,
  MouseOver,
  MouseDown,
  MouseUp
};

template <typename T> using EventHandler = void (*)(const T &);

template <typename T> class EventPublisher
{
private:
  std::unordered_map<Event, std::vector<T>> subscribers {};

public:
  auto publish(Event event, SDL_MouseButtonEvent event_data);
};

struct MouseEventData
{};

struct EventHandlers
{
  EventHandler<MouseEventData> on_click {};
  EventHandler<MouseEventData> on_mouse_down {};
};

/* int main()
{
  constexpr EventHandlers e {
      [](const A &data) { data.a; }, [](const B &data) {}};
} */
