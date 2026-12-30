#include "ktorch/ops.hpp"
#include <chrono>
#include <iostream>
#include <random>

void run_benchmark(std::size_t n)
{
    std::mt19937 rng(12345);
    std::uniform_real_distribution<double> distribution(-100.0, 100.0);
    ktorch::Tensor A(n,n);
    ktorch::Tensor B(n,n);
    for(std::size_t i=0;i<n;++i)
    {
        for(std::size_t j=0;j<n;++j)
        {
            A.at(i,j)=distribution(rng);
            B.at(i,j)=distribution(rng);
        }
    }

    using clock=std::chrono::steady_clock;
    //-------------------------------------------------------------//ijk
    clock::time_point start_1=clock::now();

    ktorch::Tensor C=ktorch::matmul(A,B);

    clock::time_point end_1=clock::now();
    std::chrono::duration<double> duration= end_1-start_1;

    std::cout<<"matmul-ijk:\n";
    std::cout<<"size:"<<n<<"\n";
    std::cout<<"spend time:"<<duration.count()*1000.0<<"ms\n";

    double count=(double)2.0*n*n*n/duration.count();
    std::cout<<"GFLOPS:"<<count/1e9<<"GFLOPS\n";
    //-------------------------------------------------------------//ikj
    clock::time_point start_2=clock::now();

    ktorch::Tensor D=ktorch::matmul2(A,B);

    clock::time_point end_2=clock::now();
    std::chrono::duration<double> duration2= end_2-start_2;

    std::cout<<"matmul-ikj:\n";
    std::cout<<"size:"<<n<<"\n";
    std::cout<<"spend time:"<<duration2.count()*1000.0<<"ms\n";

    double count2=(double)2.0*n*n*n/duration2.count();
    std::cout<<"GFLOPS:"<<count2/1e9<<"GFLOPS\n";
}


int main()
{
    run_benchmark(64);
    run_benchmark(256);
    run_benchmark(1024);
    return 0;
}