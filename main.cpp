#include "BorrowerManagement.h"
#include "Menu.h"

int main() {
	BorrowerManagement borrowerManagement;
	Menu menu(borrowerManagement);

	menu.run();

	return 0;
}

