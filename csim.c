// student id: 2025201885
// please change the above line to your student id

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

void printSummary(int hits, int misses, int evictions)
{
	printf("hits:%d misses:%d evictions:%d\n", hits, misses, evictions);
	FILE *output_fp = fopen(".csim_results", "w");
	assert(output_fp);
	fprintf(output_fp, "%d %d %d\n", hits, misses, evictions);
	fclose(output_fp);
}

void printHelp(const char *name)
{
	printf(
			"Usage: %s [-hv] -s <num> -E <num> -b <num> -t <file>\n"
			"Options:\n"
			"  -h         Print this help message.\n"
			"  -v         Optional verbose flag.\n"
			"  -s <num>   Number of set index bits.\n"
			"  -E <num>   Number of lines per set.\n"
			"  -b <num>   Number of block offset bits.\n"
			"  -t <file>  Trace file.\n\n"
			"Examples:\n"
			"  linux>  %s -s 4 -E 1 -b 4 -t traces/yi.trace\n"
			"  linux>  %s -v -s 8 -E 2 -b 4 -t traces/yi.trace\n",
			name, name, name);
}


struct line
{
	unsigned long long tag;
	unsigned long long stamp;
	int valid;
};

int main(int argc,char *argv[])
{
	int s=-1,E=-1,b=-1,verbose=0,i=1;
	char *tracefile=NULL;

	while(i<argc)
	{
		char *p=argv[i],c;
		if(p[0]!='-'||!p[1])
		{
			printHelp(argv[0]);
			return 1;
		}
		c=p[1];
		if(c=='h'&&!p[2])
		{
			printHelp(argv[0]);
			return 0;
		}
		if(c=='v'&&!p[2])
		{
			verbose=1;
			i++;
			continue;
		}
		if((c=='s'||c=='E'||c=='b'||c=='t')&&(p[2]||i+1<argc))
		{
			char *val=p[2]?p+2:argv[++i];
			if(c=='s')s=atoi(val);
			else if(c=='E')E=atoi(val);
			else if(c=='b')b=atoi(val);
			else tracefile=val;
			i++;
			continue;
		}
		printHelp(argv[0]);
		return 1;
	}
	if(s<0||E<=0||b<0||!tracefile)
	{
		printHelp(argv[0]);
		return 1;
	}

	unsigned long long S=1ull<<s;
	struct line *cache=calloc(S*E,sizeof(struct line));
	assert(cache);
	FILE *fp=fopen(tracefile,"r");
	if(!fp)
	{
		fprintf(stderr,"cannot open %s\n",tracefile);
		return 1;
	}

	int hits=0,misses=0,evictions=0;
	unsigned long long tick=0;
	char buf[256];
	while(fgets(buf,sizeof(buf),fp))
	{
		char op;
		unsigned long long addr;
		int size;
		if(sscanf(buf," %c %llx,%d",&op,&addr,&size)<3)continue;
		if(op!='L'&&op!='S')continue;

		unsigned long long set=(addr>>b)&(S-1),tag=addr>>(s+b);
		struct line *l=cache+set*E;
		int j=0;
		for(;j<E;j++)if(l[j].valid&&l[j].tag==tag)break;
		if(j<E)
		{
			hits++;
			l[j].stamp=++tick;
			if(verbose)printf("%c %llx,%d hit\n",op,addr,size);
			continue;
		}
		misses++;
		for(j=0;j<E;j++)if(!l[j].valid)break;
		if(j==E)
		{
			j=0;
			for(int k=1;k<E;k++)if(l[k].stamp<l[j].stamp)j=k;
			evictions++;
		}
		l[j].valid=1;
		l[j].tag=tag;
		l[j].stamp=++tick;
		if(verbose)printf("%c %llx,%d miss\n",op,addr,size);
	}
	fclose(fp);
	free(cache);
	printSummary(hits,misses,evictions);
	return 0;
}
//zzt