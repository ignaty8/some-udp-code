/*
    This code tries to start 2 threads that run 2 different processes. 
    Process 1 is intended to wait for 2s every time and never stop, increasing the loop counter every time
    Process 2 waits 5x for 1s, increasing loop counter 2 each time.
    Each thread has a timeout (max execution time), and a "running" flag. 
    It is not clear what the running flag is meant for (a few possibilities). 
    i will assume it is meant to be a control flag - once set to false, all other threads shuld exit also
    
    What this code will actually do if you fix the compiler erros and leave the logic unchanged:
    1. thread 1 runs continously
    2. thread 2 runs 5 iterations then exits due to returning true. `counter2` returns 5 (count depends on how the threads get scheduled).
    3. thread 1 will see the running = false flag and exit. it will have counted 3 iterations 
    (unless the scheduler ran the threads very out of sync due to high system load, in which case counter 1 may be almost any value)
    The above assumes a multi-core architecture with parallel trheads. 
    In a single-core context we will probably get the same behaviour since threads should yield on sleep rather than block on any modern arch,
    but I would suggest testing things a bit in a single-core context before moving on with this thread architecture


    a few issues: 
    - Compile error: the `running` flag is passed as a reference (copied in this case) - which is not allowed by the atomic bool type
    depending on desired behaviour, either pass as pointer or wrap it in `std:ref()` (for cross thread communication) or make a separate
    instance for each thread (no cross-thread communication, can only be used in main to monitor if threads are alive). 

    - all vriables are passed into StartThread as references. this will work in the current architecture. If every thread is launched in main, 
    then all stack and heap variables are presumably also created in main, and we have direct control over their lifetimes. However, if we call 
    StartThread in another function or thread, the behaviour can easily become undefined.

    - the mechanism for timeout and exit based on the `running` flag is implemented naively - this is not a problem 
    if Process() only does short or non-blocking operations. If Process() does long blocking operations in the future,
    the program may hang. Again, depending on context it may be intended behaviour or a bug. If the threads are meant to send TCP packets for example,
    this implementation would be sufficient. If they are supposed to run operations on large chuncks of heap memmory, then Process needs to have
    frequent `yield()` calls or similar

    Nitpicks:
    - #include <memory> is not used directly and doesn't need ot be here
    - argc and argv are not used, we can just have an int main() with no args
*/

#include <chrono>
#include <atomic>
#include <thread>
#include <functional>
#include <iostream>

using namespace std::chrono_literals;

void StartThread(
    std::thread& thread,
    std::atomic<bool>& running,
    std::function<bool(void)> Process,
    std::chrono::seconds timeout)
{
    thread = std::thread(
        [&running, Process = std::move(Process), timeout] ()
        {
            auto start = std::chrono::high_resolution_clock::now();
            while(running)
            {
                bool aborted = Process();

                auto end = std::chrono::high_resolution_clock::now();
                auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
                if (aborted || duration > timeout)
                {
                    running = false;
                    break;
                }
            }
        }
    );
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;
    std::atomic<bool> my_running;
    my_running = true;
    std::thread my_thread1, my_thread2;
    std::atomic<int> loop_counter1{0}, loop_counter2{0};

    // start actions in seprate threads and wait of them

    StartThread(
        my_thread1,
        std::ref(my_running), 
        [&]()
        {
            // "some actions" simulated with waiting
            std::this_thread::sleep_for(std::chrono::milliseconds(2000));
            loop_counter1++;
            return false;
        },
        10s // loop timeout
    ); 

    StartThread(
        my_thread2,
        std::ref(my_running), 
        [&]()
        {
            // "some actions" simulated with waiting 
            if (loop_counter2 < 5)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(1000));
                loop_counter2++;
                return false;
            }
            return true;
        },
        10s // loop timeout
    ); 


    my_thread1.join();
    my_thread2.join();

    // print execlution loop counters
    std::cout << "C1: " << loop_counter1.load() << " C2: " << loop_counter2.load() << std::endl;
}
