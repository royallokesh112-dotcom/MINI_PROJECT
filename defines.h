//defines.h
#define WRITEBYTE(WORD,STARTBIT,BYTE) \
        WORD=((WORD&~(0xFF<<STARTBIT))| \
				      (BYTE<<STARTBIT))

#define READBIT(WORD,BIT) ((WORD>>BIT)&1)

//add more as & when required for future
//reusability
