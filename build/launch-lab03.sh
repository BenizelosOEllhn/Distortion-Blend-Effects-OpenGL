#!/bin/sh
bindir=$(pwd)
cd /Users/konstantinoskanellopoulos/Downloads/lab03/lab03/
export 

if test "x$1" = "x--debugger"; then
	shift
	if test "x" = "xYES"; then
		echo "r  " > $bindir/gdbscript
		echo "bt" >> $bindir/gdbscript
		GDB_COMMAND-NOTFOUND -batch -command=$bindir/gdbscript  $<TARGET_FILE;lab03> 
	else
		"$<TARGET_FILE;lab03>"  
	fi
else
	"$<TARGET_FILE;lab03>"  
fi
