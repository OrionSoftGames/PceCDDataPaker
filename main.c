// PC Engine CD Data Paker - by Orion_ [2009-2010]

// http://onorisoft.free.fr/

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int		main(int argc, char **argv)
{
	FILE			*in, *out, *outh;
	unsigned int	i, size, nsize, offset;
	char			*data, fname[32];
	int				asmmode, sector_offset;

	printf("PCe CD Data Paker v2 - by Orion_ [2009-2010] http://onorisoft.free.fr/\n\n");

	if (!(argc > 4))
	{
		printf("Usage:\tpcecdpak sector_offset bigfile.bin reffile[.h|.inc] file0.bin [... fileN.bin]\nNote: If reffile extension = .inc -> assembly output\n\n");
		getchar();
		return (-1);
	}

	sector_offset = atoi(argv[1]);

	out = fopen(argv[2], "wb");
	if (!out)
	{
		printf("ERROR: Can't create file '%s'.\n", argv[1]);
		system("pause");
		return (-1);
	}
	outh = fopen(argv[3], "w");
	if (!outh)
	{
		printf("ERROR: Can't create file '%s'.\n", argv[2]);
		system("pause");
		return (-1);
	}

	asmmode = 0;
	if (strstr(argv[3], ".inc"))
		asmmode = 1;

	if (asmmode)
		fprintf(outh, "; PCe CD Data Paker Offset for File %s\n\n", argv[2]);
	else
		fprintf(outh, "/* PCe CD Data Paker Offset for File %s */\n\n", argv[2]);

	offset = 0;
	for (i = 4; i < argc; i++)
	{
		in = fopen(argv[i], "rb");
		if (!in)
		{
			printf("ERROR: Can't open file '%s'.\n", argv[i]);
			system("pause");
			return (-1);
		}

		fseek(in, 0, SEEK_END);
		size = ftell(in);
		fseek(in, 0, SEEK_SET);

		nsize = (size + 2047) & 0xFFFFF800;	// round up to 2048

		data = malloc(nsize);
		memset(data, 0, nsize);
		fread(data, 1, size, in);
		fwrite(data, 1, nsize, out);
		free(data);

		strcpy(fname, argv[i]);
		*strchr(fname, '.') = '_';
		if (asmmode)
		{
			fprintf(outh, "OFS_%s\tequ\t%d\n", fname, (offset / 2048) + sector_offset);
			fprintf(outh, "SIZE_%s\tequ\t%d\n", fname, size);
		}
		else
		{
			fprintf(outh, "#define\tOFS_%s\t%d\n", fname, (offset / 2048) + sector_offset);
			fprintf(outh, "#define\tSIZE_%s\t%d\n", fname, size);
		}
		offset += nsize;

		fclose(in);
	}

	fclose(out);
	fclose(outh);

	printf("done...\n");

	return (0);
}
