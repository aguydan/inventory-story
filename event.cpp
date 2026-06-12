#include "event.h"
#include <SDL3/SDL_events.h>

template <typename T>
auto EventPublisher<T>::publish(Event event, SDL_MouseButtonEvent event_data)
{
  switch (event) {
    case Event::Click: {
      for (const auto &subscriber : subscribers[event]) {
        subscriber.on_click(event_data);
      }
      break;
    }
  }
}
