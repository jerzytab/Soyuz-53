#pragma once

// Ktore misje gracz juz odblokowal; plik zawiera ich liczbe

#include <algorithm>
#include <fstream>

using namespace std;

const char *const PROGRESS_FILE = "progress.txt";

// Pierwsza misja jest otwarta zawsze, takze gdy pliku nie ma albo jest uszkodzony
inline int loadUnlocked(int missions)
{
    ifstream file(PROGRESS_FILE);
    int unlocked = 1;
    file >> unlocked;
    return max(1, min(missions, unlocked));
}

inline void unlockMission(int number, int missions)
{
    if (number > loadUnlocked(missions))
        ofstream(PROGRESS_FILE) << number << "\n";
}
