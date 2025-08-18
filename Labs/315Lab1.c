#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI acos(-1,0)
#endif

int main() {
	int pgmNumber;
	float cubicWater=7.481;
	float galWater=0.28;
	do{
	printf("For a hot tub configuration calculation, please enter 1.\n");
	printf("For a pool configuration calculation, please enter 2.\n");
	printf("To exit the program, please type in 3.\n");
	printf("Please enter an option: ");
	scanf("%i",&pgmNumber);

	if (pgmNumber==1){
		float tubWidth, tubDepth, tubRadius, tubVolume, tubGal, tubCost, tubRealDepth;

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
		printf("The width of the hot tub is: %.2f feet\n",tubWidth);
		printf("\nThe depth of the hot tub is: %.2f feet\n",tubRealDepth);
		printf("\nThe volume of the hot tub is: %.2f cubic feet\n",tubVolume);
		printf("\nThe total amount of water needed is: %.2f gallons\n",tubGal);
		printf("\nThe total cost of water needed is: $%.2f dollars\n",tubCost);
		}

	if (pgmNumber==2){
		float poolWidth, poolLength, poolVolume, poolGal, poolCost;
    		float shallowDepth, shallowRealDepth, shallowLength, shallowLimit, shallowVolume;
		float deepDepth, deepRealDepth, deepLength, deepLimit, deepVolume;
		float walkInLength, walkInLimit, walkInVolume;
		float transitionLength, transitionVolume;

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

		printf("The length of the pool is: %.2f feet\n",poolLength);
		printf("\nThe width of the pool is: %.2f feet\n",poolWidth);
		printf("\nThe length of the walk in is: %.2f feet\n",walkInLength);
		printf("\nThe length of the shallow end is: %.2f feet\n",shallowLength);
		printf("\nThe length of the transition from the shallow end to the deep end is: %.2f feet\n",transitionLength);
		printf("\nThe length of the deep end is: %.2f feet\n",deepLength);
		printf("\nThe depth of the shallow end is: %.2f feet\n",shallowRealDepth);
		printf("\nThe depth of the deep end is: %.2f feet\n",deepRealDepth);
		printf("\nThe volume of the walk in is: %.2f feet\n",walkInVolume);
		printf("\nThe volume of the shallow end is: %.2f feet\n",shallowVolume);
		printf("\nThe volume of the transition from the shallow end to the deep end is: %.2f feet\n",transitionVolume);
		printf("\nThe volume of the deep end is: %.2f feet\n",deepVolume);
		printf("\nThe total volume of the pool is: %.2f cubic feet\n",poolVolume);
		printf("\nThe total amount of water needed is: %.2f gallons\n",poolGal);
		printf("\nThe total cost of water needed is: $%.2f dollars\n",poolCost);
}

	if (pgmNumber==3){
		printf("Thank you for using the hot tub/pool configuration calculator. Have a great day!");
	return 0;
	}
	if (pgmNumber>3){
		printf("This option is invalid Please enter a number between 1 and 3\n");
	}

}while (pgmNumber !=3);

}
