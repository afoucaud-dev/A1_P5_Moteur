#include "InputManager.h"



InputManager::InputManager()
{
	std::memset(m_states, 0, sizeof(State) * SDL_SCANCODE_COUNT);
}



InputManager* InputManager::Get()
{
	static InputManager instance;
	return &instance;
}



void InputManager::Update()
{
	for (int i = 0; i < SDL_SCANCODE_COUNT; ++i)
	{
		if (m_states[i].isDown)
			m_states[i].isHeld = true;

		if (m_states[i].isUp)
			m_states[i].isHeld = false;

		m_states[i].isDown = false;
		m_states[i].isUp = false;
	}

	SDL_Event event;
	while (SDL_PollEvent(&event))
	{
		switch (event.type)
		{
		case SDL_EVENT_KEY_DOWN:
		{
			if (event.key.repeat)
				break;

			m_states[event.key.scancode].isDown = true;

			break;
		}
		case SDL_EVENT_KEY_UP:
		{
			m_states[event.key.scancode].isUp = true;

			break;
		}
		}
	}
}



bool InputManager::IsDown(SDL_Keycode key)
{
	SDL_Scancode sc = SDL_GetScancodeFromKey(key, NULL);
	return m_states[sc].isDown;
}



bool InputManager::IsHeld(SDL_Keycode key)
{
	SDL_Scancode sc = SDL_GetScancodeFromKey(key, NULL);
	return m_states[sc].isHeld;
}



bool InputManager::IsUp(SDL_Keycode key)
{
	SDL_Scancode sc = SDL_GetScancodeFromKey(key, NULL);
	return m_states[sc].isUp;
}