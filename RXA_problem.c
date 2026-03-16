#include <stdlib>

char nextsym();

int is_automate() {
	state = 1;
	for(;;) {
		char c = nextysm();
		switch(c) {
			case 'a': {
				switch (state) {
					case 1: state = 1; break;
					case 2: state = 1; break;
					case 3: state = 5; break;
					case 4: state = 5; break;
				}
				break;
			}
			case 'b': {
				switch (state) {
					case 1: state = 2; break;
					case 2: state = 2; break;
					case 3: state = 4; break;
					case 4: state = 4; break;
				}
				break;
			}
			case 'c': {
				switch (state) {
					case 1: state = 5; break;
					case 2: state = 3; break;
					case 3: state = 3; break;
					case 4: state = 3; break;
				}
				break;
			}
			default: return -1;
		}
	}	
	return !(state == 5);
}
