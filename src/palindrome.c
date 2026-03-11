#include <stdio.h>
int checkPalindrome(int n) {
	int i = 0,j = 0;
	int a[100];
	a[0] = 0;
	while(n){
		a[i++] = n%10;
		n /= 10;
	}
	--i;
	while (i > j) {
		if (a[i] != a[j]) {
			return 0;
		}
		--i;
		++j;
	}
	return 1;
}

int main() {
	int n;
	scanf("%d", &n);
	if (checkPalindrome(n)) {
		printf("Y\n");
	} else {
		printf("N\n");
	}
	return 0;
}
