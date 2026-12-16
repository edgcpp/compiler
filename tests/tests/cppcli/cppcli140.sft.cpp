/* Created on 10/07/11. */
/* GNATS entry EDGcpfe/12324. */
//type:fp
//options_all:--cppcli 
/*****************************************************************************
*  Copyright (C) Microsoft Corp 1999.  All rights reserved.
*
*  Run:  cl /CLR comeh001.cpp 
*
*  Description: Basic exception test 
*               
*  Author: Steve Toscano ( stoscano )
*
*  Date created: 5/13/99 
*
*****************************************************************************/

//# Expects: Success

using namespace System;

#define ARR_SIZE 30

int main()
{
	array<int>^ a1 =  gcnew array<int>(ARR_SIZE);

	int size = a1->Length;

	try {
		int i = a1[ARR_SIZE];
	}
	catch (IndexOutOfRangeException ^e) {
		return 0;
	}

	return(1);
}

