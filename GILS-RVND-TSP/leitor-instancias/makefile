#detecta se o sistema é de 32 ou 64 bits
BITS_OPTION = -m64

#### define o compilador
CPPC = g++
#############################

#### opcoes de compilacao e includes
CCOPT = $(BITS_OPTION) -O3 -fPIC -fexceptions -DNDEBUG -DIL_STD -std=c++0x
CONCERTINCDIR = $(CONCERTDIR)/include
CCFLAGS = $(CCOPT) -I$(SRCDIR)
#############################

#### flags do linker
#############################

#### diretorios com os source files e com os objs files
SRCDIR = src
OBJDIR = obj
#############################

#### lista de todos os srcs e todos os objs
SRCS_TSP = $(wildcard $(SRCDIR)/tsp/*.cpp) $(SRCDIR)/Data.cpp
SRCS_MLP = $(wildcard $(SRCDIR)/mlp/*.cpp) $(SRCDIR)/Data.cpp

OBJS_TSP = $(patsubst $(SRCDIR)/tsp/%.cpp,$(OBJDIR)/%.o,$(wildcard $(SRCDIR)/tsp/*.cpp)) $(OBJDIR)/Data.o
OBJS_MLP = $(patsubst $(SRCDIR)/mlp/%.cpp,$(OBJDIR)/%.o,$(wildcard $(SRCDIR)/mlp/*.cpp)) $(OBJDIR)/Data.o
#############################

#### regra principal, gera o executavel
tsp: $(OBJS_TSP)
	@echo "\033[31m \nLinking TSP: \033[0m"
	$(CPPC) $(BITS_OPTION) $^ -o $@ $(CCLNFLAGS)

mlp: $(OBJS_MLP)
	@echo "\033[31m \nLinking MLP: \033[0m"
	$(CPPC) $(BITS_OPTION) $^ -o $@ $(CCLNFLAGS)	
############################

#inclui os arquivos de dependencias
-include $(OBJS_TSP:.o=.d)
-include $(OBJS_MLP:.o=.d)

#regra para cada arquivo objeto: compila e gera o arquivo de dependencias do arquivo objeto
#cada arquivo objeto depende do .c e dos headers (informacao dos header esta no arquivo de dependencias gerado pelo compiler)
$(OBJDIR)/%.o: $(SRCDIR)/tsp/%.cpp
	@mkdir -p obj
	@echo  "\033[31m \nCompiling $<: \033[0m"
	$(CPPC) $(CCFLAGS) -c $< -o $@
	@echo  "\033[32m \ncreating $< dependency file: \033[0m"
	$(CPPC) $(CCFLAGS) -MM $< > $(basename $@).d
	@mv -f $(basename $@).d $(basename $@).d.tmp #proximas tres linhas colocam o diretorio no arquivo de dependencias (g++ nao coloca, surprisingly!)
	@sed -e 's|.*:|$(basename $@).o:|' < $(basename $@).d.tmp > $(basename $@).d
	@rm -f $(basename $@).d.tmp

$(OBJDIR)/%.o: $(SRCDIR)/mlp/%.cpp
	@mkdir -p obj
	@echo "\033[31m \nCompiling $<: \033[0m"
	$(CPPC) $(CCFLAGS) -c $< -o $@
	@echo "\033[32m \ncreating $< dependency file: \033[0m"
	$(CPPC) $(CCFLAGS) -MM $< > $(basename $@).d
	@mv -f $(basename $@).d $(basename $@).d.tmp
	@sed -e 's|.*:|$(basename $@).o:|' < $(basename $@).d.tmp > $(basename $@).d
	@rm -f $(basename $@).d.tmp

$(OBJDIR)/Data.o: $(SRCDIR)/Data.cpp
	@mkdir -p obj
	@echo "\033[31m \nCompiling $<: \033[0m"
	$(CPPC) $(CCFLAGS) -c $< -o $@
	@echo "\033[32m \ncreating $< dependency file: \033[0m"
	$(CPPC) $(CCFLAGS) -MM $< > $(basename $@).d
	@mv -f $(basename $@).d $(basename $@).d.tmp
	@sed -e 's|.*:|$(basename $@).o:|' < $(basename $@).d.tmp > $(basename $@).d
	@rm -f $(basename $@).d.tmp	

#delete objetos e arquivos de dependencia
clean:
	@echo "\033[31mcleaning obj directory \033[0m"
	@rm -f tsp mlp $(OBJDIR)/*.o $(OBJDIR)/*.d

rebuild: clean tsp
