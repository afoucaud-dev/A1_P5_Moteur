#include "Application.h"


int main()
{
	Application::Get()->Init();
	Application::Get()->Update();
	return 0;
}