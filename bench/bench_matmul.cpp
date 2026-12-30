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
    clock::time_point start_1=clock::now();

    ktorch::Tensor C=ktorch::matmul(A,B);

    clock::time_point end_1=clock::now();
    std::chrono::duration<double> duration= end_1-start_1;


    std::cout<<"size:"<<n<<"\n";
    std::cout<<"spend time:"<<duration.count()*1000.0<<"ms\n";

    double count=(double)2.0*n*n*n/duration.count();
    std::cout<<"GFLOPS:"<<count/1e9<<"GFLOPS\n";
}

int main()
{
    run_benchmark(64);
    run_benchmark(256);
    return 0;
}