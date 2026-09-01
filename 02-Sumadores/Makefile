all: bin SumarBytes SumarInts SumarInt_Ns SumarDecimalesScanf SumarDecimalesGetNextDecimal SumarX

bin:
	mkdir -p bin
SumarBytes: SumarBytes.h
	gcc SumarBytes.c -o bin/SumarBytes
SumarInts: SumarInts.h
	gcc SumarInts.c -o bin/SumarInts


SumarInt_Ns:
	gcc SumarInt_Ns.c -o bin/SumarInt_Ns
SumarDecimalesScanf:
	gcc SumarDecimalesScanf.c -o bin/SumarDecimalesScanf
SumarDecimalesGetNextDecimal: SumarDecimalesGetNextDecimal.h
	gcc SumarDecimalesGetNextDecimal.c -o bin/SumarDecimalesGetNextDecimal
SumarX: SumarX.h
	gcc SumarX.c -o bin/SumarX

clean:
	rm -rf bin 
