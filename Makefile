COMP = gcc
FLAGS =-Wall -Wextra -Wshadow -Wunreachable-code -Wredundant-decls -Wmissing-declarations -Wold-style-definition -Wmissing-prototypes -Wdeclaration-after-statement -Wno-return-local-addr -Wunsafe-loop-optimizations -Wuninitialized -Werror
DEBUG = -g
PROGRAM = tarasaur
PROGRAM2 =
PROGRAM3 =
PROGRAM4 =
PROGS = $(PROGRAM) $(PROGRAM2) $(PROGRAM3) $(PROGRAM4)
INCLUDES = tarasaur.h
all: $(PROGS)

$(PROGRAM): $(PROGRAM).o
	$(COMP) $(FLAGS) $(DEBUG) -o $@ $^ -lz

$PROGRAM).o: $(PROGRAM).c $(INCLUDES)
	$(COMP) $(FLAGS) $(DEBUG) -c $<

clean cls:
	rm -f *.o $(PROGS) *~ \#*
tar:
	tar cvfa bin_files_${LOGNAME}.tar.gz *.[ch] [mM]akefile

gotta git gat:
	if [ ! -d .git ] ; then git init; fi
	git add *.[ch] ?akefile
	git commit -m "The Black Eyed Peas - check in"


.PHONY: clean ci tar git
