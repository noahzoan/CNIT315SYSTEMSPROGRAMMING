#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI acos(-1,0)
#endif
//hot tub volume calculator function
void htVolume(){
float tubWidth, tubDepth, tubRadius, tubVolume, tubGal, tubCost, tubRealDepth;
float cubicWater=7.481;
float galWater=0.28;

	do{
	printf("What is the width of the hot tub? (8-14 feet): ");
	scanf("%f",&tubWidth);
	   	if (tubWidth<8 || tubWidth>14){
		printf("Entry is invalid. Please enter a value between 8 and 14 feet.\n");
	   	}
	} while (tubWidth<8 || tubWidth>14);

	do{
	printf("What is the depth of the hot tub? (3-5 feet): ");
	scanf("%f", &tubDepth);
	   	if (tubDepth<3 || tubDepth>5){
 		printf("Entry is invalid. Please enter a value between 3 and 5 feet.\n");
	   	}
	} while (tubDepth<3 || tubDepth>5);

		tubRealDepth=(tubDepth-0.5);
		tubRadius=tubWidth/2;
		tubVolume=tubRadius*tubRadius*M_PI*tubRealDepth;
		tubGal=tubVolume*cubicWater;
		tubCost=tubGal*galWater;
		printf("\nThe volume of the hot tub is: %.2f cubic feet\n",tubVolume);
		printf("\nThe total amount of water needed is: %.2f gallons\n",tubGal);
}
//pool volume calculator function
void pVolume() {
	float poolWidth, poolLength, poolVolume, poolGal, poolCost;
    	float shallowDepth, shallowRealDepth, shallowLength, shallowLimit, shallowVolume;
	float deepDepth, deepRealDepth, deepLength, deepLimit, deepVolume;
	float walkInLength, walkInLimit, walkInVolume;
	float transitionLength, transitionVolume;
	float cubicWater=7.481;
	float galWater=0.28;

	do{
	printf("What is the length of the pool? (40-70 feet): ");
	scanf("%f",&poolLength);
		 if (poolLength<40 || poolLength>70){
		 printf("Entry is invalid. Please enter a value between 40 and 70 feet.\n");
		 }
	} while (poolLength<40 || poolLength>70);
	walkInLimit=(poolLength/3);
	shallowLimit=(poolLength/2);
	deepLimit=(poolLength/2);

	do{
	printf("What is the width of the pool? (15-30 feet): ");
	scanf("%f",&poolWidth);
		 if (poolWidth<15 || poolWidth>30){
		 printf("Entry is invalid. Please enter a value between 15 and 30 feet.\n");
		 }
		} while (poolWidth<15 || poolWidth>30);

	do{
	printf("What is the length of the walk-in of the pool? (5-%.2f): ",walkInLimit);
	scanf("%f",&walkInLength);
		 if (walkInLength<5 || walkInLength>walkInLimit){
		 printf("Entry is invalid. Please enter a value between 5 and  %.2f feet.\n",walkInLimit);
		 }
	} while (walkInLength<5 || walkInLength>walkInLimit);

	do{
	printf("What is the length of the shallow end of the pool? (10-%.2f): ",shallowLimit);
	scanf("%f",&shallowLength);
		 if (shallowLength<5 || shallowLength>shallowLimit){
		 printf("Entry is invalid. Please enter a value between 10 and  %.2f feet.\n",shallowLimit);
		 }
	} while (shallowLength<5 || shallowLength>shallowLimit);

	do{
	printf("What is the length of the deep end of the pool? (12-%.2f): ",deepLimit);
	scanf("%f",&deepLength);
		 if (deepLength<5 || deepLength>deepLimit){
		 printf("Entry is invalid. Please enter a value between 12 and  %.2f feet.\n",deepLimit);
		 }
	} while (deepLength<5 || deepLength>deepLimit);

	transitionLength=(poolLength-walkInLength-shallowLength-deepLength);

	do{
	printf("What is the depth of the shallow end of the pool? (0-5 feet): ");
	scanf("%f",&shallowDepth);
		 if (shallowDepth<0 || shallowDepth>5){
		 printf("Entry is invalid. Please enter a value between 0 and 5 feet.\n");
		 }
	} while (shallowDepth<0 || shallowDepth>5);

	do{
	printf("What is the depth of the deep end of the pool? (6-15 feet): ");
	scanf("%f",&deepDepth);
		 if (deepDepth<6 || deepDepth>15){
		 printf("Entry is invalid. Please enter a value between 6 and 15 feet.\n");
		 }
	} while (deepDepth<6 || deepDepth>15);
		if (shallowDepth<0.5){
		shallowRealDepth=shallowDepth;
	}
	else{
	shallowRealDepth=(shallowDepth-0.5);
	}
	deepRealDepth=(deepDepth-0.5);

	transitionLength=(poolLength-walkInLength-shallowLength-deepLength);

	walkInVolume=(((shallowRealDepth*walkInLength)/2)*poolWidth);

	shallowVolume=((shallowLength*shallowRealDepth)*poolWidth);

	transitionVolume=(((deepRealDepth+shallowRealDepth)*(transitionLength/2))*poolWidth);

	deepVolume=((deepLength*deepRealDepth)*poolWidth);

	poolVolume=(walkInVolume+shallowVolume+transitionVolume+deepVolume);

	poolGal=poolVolume*cubicWater;

	poolCost=poolGal*galWater;

	printf("\nThe total volume of the pool is: %.2f cubic feet\n",poolVolume);
	printf("\nThe total amount of water needed is: %.2f gallons\n",poolGal);
	printf("\nThe total cost of water needed is: $%.2f dollars\n",poolCost);
}
//factorial function
int factorial(int n) {
	if (n==0){
	return 1;
	}
	else{
	return n*factorial(n-1);
	}
}
//towers of hanoi function
void runHanoi (int n, char x, char y, char z){
	if (n==1){
		printf("\nMove disk %i from Peg %c to Peg %c\n",n,x,y);
	}
	else{
		runHanoi ((n-1), x, z, y);
		printf("\nMove disk %i from Peg %c to Peg %c\n",n,x,y);
		runHanoi ((n-1), z, y, x);
	}
}
//fibonacci function
int fibonacci(int n){
	if (n==0){
		return 0;
	}
	else if (n==1){
		return 1;
	}
	else{
		return fibonacci(n-1)+fibonacci(n-2);
	}
}
//sum on n function
int nSums(int n){
	if(n!=0){
		return n+nSums(n-1);
	}
	else{
		return n;
	}
}
//main function
int main() {
	int counter=0;
	int choiceNum;

	do{ //do while loop asking user to select a certain function
	printf("If you would like to calculate the volume of a hottub, please enter 1.\n");
	printf("If you would like to calculate the volume of a pool, please enter 2.\n");
	printf("If you would like to run a Factorial function, please enter 3.\n");
	printf("If you would like to run the Towers of Hanoi function, please enter 4.\n");
	printf("If you would like to run a Fibonacci function, please enter 5.\n");
	printf("If you would like to run a Sum of N function, please enter 6.\n");
	printf("To exit the program, please type in 7.\n");
	printf("Please enter an option: ");
	scanf("%i",&choiceNum);

	if (choiceNum==1){
		counter++;
		htVolume(); //calling upon the hot tub volume calculator function
	}

	if (choiceNum==2){
		counter++;
		pVolume(); //calling upon the pool volume calculator function
	}

	if (choiceNum==3){
		counter++;
		int n;
		printf("Please enter a number that you would like to find the factorial of: ");
		scanf("%i",&n);
		printf("The factorial of %i is: %i\n", n, factorial(n)); //calling upon factorial function
	}

	if (choiceNum==4){
		counter++;
		int n;
		printf("Please enter the number of disks in the tower: ");
		scanf("%i",&n);
		runHanoi(n,'A','C','B'); //A, C, and B are the names of the towers
	}

	if (choiceNum==5){
		counter++;
		int n;
		printf("What number would you would to find the Fibonacci sequence of?: ");
		scanf("%i",&n);
		for (int i=1; i<=n; i++){ //for loop to calculate fibonacci sequence
			printf("%d,",fibonacci(i));
		}
		printf("\n");
	}

	if (choiceNum==6){
		counter++;
		int n;
		printf("Please enter a positive integer: ");
		scanf("%i",&n);
		printf("Your number is %i and the sum of all integers up to %i is %i\n",n,n,nSums(n));//calling sum of n integers function
	}

	if (choiceNum==7){
		return counter;
		printf("Thank you for using the program. Have a great day!\n");
	return 0;
	}

	if (choiceNum>7){
		printf("This option is invalid Please enter a number between 1 and 7\n");
	}

}while (choiceNum !=7);

}
