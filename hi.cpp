#include<iostream>
#include<vector>
#include<cstdlib>
#include<chrono>
using namespace std;
using namespace chrono;
//Insertion Sort
void insertionSort(vector<int>&arr){
    for(int i=1;i<arr.size();i++){
        int key=arr[i];
        int j=i-1;
        while(j>=0 && arr[j]>key){
            arr[j+1]=arr[j];
            j--;
        }
        arr[j+1]=key;
    }
}
//Merge Sort
void merge(vector<int>&arr,int left,int mid,int right){
    vector<int>temp(right-left + 1);
    int i=left;
    int j=mid+1;
    int k=0;
    while(i<=mid && j<=right){
        if(arr[i]<arr[j]){
            temp[k++]=arr[i++];
        }
        else{
            temp[k++]=arr[j++];
        }
    }
    while(i<=mid){
        temp[k++]=arr[i++];
    }
    while(j<=right){
        temp[k++]=arr[j++];
    }
    for(int i=0;i<temp.size();i++){
        arr[left+i]=temp[i];
    }
}
void mergeSort(vector<int>&arr,int left,int right){
    if(left>=right){
        return;
    }
    int mid=(left+right)/2;
    mergeSort(arr,left,mid);
    mergeSort(arr,mid+1,right);
    merge(arr,left,mid,right);
}
//Quick Sort
int partition(vector<int>&arr,int low,int high){
    int pivot=arr[high];
    int i=low-1;
    for(int j=low;j<high;j++){
        if(arr[j]<pivot){
            i++;
            swap(arr[i],arr[j]);
        }
    }
    swap(arr[i+1],arr[high]);
    return i+1;
}
void quickSort(vector<int>&arr,int low,int high){
    if(low<high){
        int piv=partition(arr,low,high);
        quickSort(arr,low,piv-1);
        quickSort(arr,piv+1,high);
    }
}
int main(){
    srand(time(0));
    cout<<"Student Name: Piyal Biswas"<<endl<<"Student ID: C243201"<<endl<<endl;
    vector<int>sizes={10,100,1000,10000,100000};
    for(int size : sizes){
        //Generating Dataset
        vector<int>original(size);
        for (int i=0;i<size;i++){
            original[i]=rand()%100000;
        }
        //Insertion Sort
        vector<int>arr1=original;
        auto start=high_resolution_clock::now();
        insertionSort(arr1);
        auto end=high_resolution_clock::now();
        double time=duration<double>(end-start).count();
        cout<<"Algorithm: Insertion Sort"<<endl;
        cout<<"Input Size: "<<size<<endl;
        cout<<"Execution Time: "<<time<<" seconds"<<endl<<endl;
        //Merge Sort
        vector<int>arr2=original;
        start=high_resolution_clock::now();
        mergeSort(arr2,0,size-1);
        end=high_resolution_clock::now();
        time=duration<double>(end-start).count();
        cout<<"Algorithm: Merge Sort"<<endl;
        cout<<"Input Size: "<<size<<endl;
        cout<<"Execution Time: "<<time<<" seconds"<<endl<<endl;
        //Quick Sort
        vector<int>arr3=original;
        start=high_resolution_clock::now();
        quickSort(arr3,0,size - 1);
        end=high_resolution_clock::now();
        time=duration<double>(end-start).count();
        cout<<"Algorithm: Quick Sort"<<endl;
        cout<<"Input Size: "<< size<<endl;
        cout<<"Execution Time: "<<time<<" seconds"<<endl<<endl;
    }
    return 0;
}