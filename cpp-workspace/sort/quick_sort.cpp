#include<bits/stdc++.h>
using namespace std;
int partition(int a[],int l,int r)
{
    int pivot=a[r];
    int i=r;
    for(int j=0;j<r;j++)
    {
        if(a[j]<pivot)
        {
            swap(a[i],a[j]);
            pivot=a[j];
            while(a[i]<pivot)
            {
                i--;
                if(i==j)
                {
                    break;
                }
            }
            swap(a[i],a[j]);
            pivot=a[i];
            if(i==j)
            {
                break;
            }
        }
        
    }
    return i;
}

void myqsort(int a[],int l,int r)
{
    if(l<r)
    {
        int p=partition(a,l,r);
        myqsort(a,l,p-1);
        myqsort(a,p+1,r);
    }
}

int main()
{
    int a[10]={1,2,7,4,2,1,5,6,3,7};
    myqsort(a,0,9);  
    for(int i=0;i<10;i++)
    {
        cout<<a[i]<<" ";
    }  


}