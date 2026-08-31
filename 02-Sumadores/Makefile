all: bin SumarInt_Ns SumarDecimalesScanf SumarDecimalesGetNextDecimal  
bin:
	mkdir -p bin

SumarInt_Ns:
	gcc SumarInt_Ns.c -o bin/SumarInt_Ns
SumarDecimalesScanf:
	gcc SumarDecimalesScanf.c -o bin/SumarDecimalesScanf
SumarDecimalesGetNextDecimal: SumarDecimalesGetNextDecimal.h
	gcc SumarDecimalesGetNextDecimal.c -o bin/SumarDecimalesGetNextDecimal

clean:
	rm -rf bin 
	