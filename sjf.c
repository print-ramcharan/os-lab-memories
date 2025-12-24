#include<stdio.h>
#include<unistd.h>


int main(){

	int n;
	printf("Enter number of porcesses:");
	scanf("%d",&n);
	
	int at[n],bt[n],ct[n],tat[n],wt[n],a_tat = 0,a_wt = 0, completed[n];

	printf("Enter Arrival, Burst Times:\n");
	
	for(int i = 0; i < n; i ++){
		
		printf("Enter Arrival, Burst: ");
		scanf("%d %d", &at[i],&bt[i]);
        completed[i] = 0;
	}


	// for(int i = 0; i < n - 1; i ++){
	// 	for(int j = 0; j < n - i - 1; j ++){
	// 		if(bt[j] > bt[j + 1]){
				
	// 			int temp = bt[j];
	// 			bt[j] = bt[j + 1];
	// 			bt[j + 1] = temp;
                
    //             temp = at[j];
	// 			at[j] = at[j + 1];
	// 			at[j + 1] = temp;
	// 		}
	// 	}
	// }

    int time = 0;
    int completed = 0;

    while(completed < n){
        int idx = -1;
        int min_bt = 1e9;
        for(int i = 0; i < n; i ++){
            if(!completed[i] && at[i] <= time){
                if(bt[i] < min_bt){
                    min_bt = bt[i];
                    idx = i;
                }
            }
        }
        if(idx 
        
        )
    }

	
	ct[0] = at[0] + bt[0];
                
                for(int j = 0; j < n; j ++){

                }
            })
        }
    }

	
	ct[0] = at[0] + bt[0];
	tat[0] = ct[0] - at[0];
	wt[0] = tat[0] - bt[0];
	a_tat += tat[0];
	a_wt += wt[0];
	
	for(int i = 1; i < n ; i ++){

		if( at[i] > ct[i - 1]){
			ct[i]  = at[i] + bt[i];
		}
		else{
			ct[i] = ct[i - 1] +  bt[i];
		}

		tat[i] = ct[i] - at[i];
		wt[i] = tat[i] - bt[i];
		a_tat += tat[i];
		a_wt += wt[i];
	}
	for(int i = 0; i < n; i ++){

		printf(" %d, %d, %d, %d, %d\n", at[i], bt[i], ct[i], tat[i], wt[i]);
	}
	
	printf("Sum TAT: %d\n", a_tat);
printf("Sum WT: %d\n", a_wt);

	printf("Average tat: %.2f\n",(double) a_tat/n);
	printf("Average wt: %.2f\n ",(double) a_wt/n);
	

	return 0;

}
