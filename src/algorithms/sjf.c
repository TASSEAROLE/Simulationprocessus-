#include "../../include/algorithms/sjf.h"

void sjf(Process processes[])
{
	sortProcesses(processes, 2);
	scheduling(processes);
}

char *sjf_desc() // fonction qui fournit une description succinte de l'algo sjf
{
	char *desc = "Short Job First :This algorithm select the process with the shortest execution time to be executed first.\nThis helps minimize the average waiting time for processes. .";
	return desc;
}