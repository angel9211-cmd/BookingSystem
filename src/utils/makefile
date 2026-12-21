
all:
	cc -c readUtils.c
	cc -c DBUtils.c
	cc -c writeUtils.c
	cc -c timeChecker.c
	cp *.o *.h ../server
	cp *.o *.h ../client
	
clean: 
	rm -f core *.o 
