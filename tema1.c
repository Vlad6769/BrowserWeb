/*NĂSTASE Vlad - 313CC*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// vector de structuri pentru retinerea paginilor
struct vec_pagina {
	struct page *page;
} pagina[50];

// structura unei pagini
struct page {
	int id;
	char url[50];
	char *description;
};

// structura unei stive
struct stack {
	struct page *pagina;
	struct stack *next;
};

// structura unui tab
struct tab {
	int id;
	struct page *currentPage;
	struct stack *backwardStack;
	struct stack *forwardStack;
};

// lista dubla circulara cu toate taburile
// primul tab din browser e santinela
struct tabsList {
	struct tab *tab;
	struct tabsList *next;
	struct tabsList *prev;
};

// structura unui browser
struct browser {
	struct tab *current;
	struct tabsList list;
};

// initializez browser-ul
struct browser *initTabs(struct browser *browser)
{
	struct tabsList *tab_0;
	struct tabsList *s = &browser->list;

	tab_0 = (struct tabsList *)malloc(sizeof(struct tabsList));
	tab_0->tab = (struct tab *)malloc(sizeof(struct tab));
	pagina[0].page = (struct page *)malloc(sizeof(struct page));

	// setez pagina 0 si tabul 0
	char aux[100];
	strcpy(aux, "Computer Science");
	pagina[0].page->description = malloc(sizeof(char) * (strlen(aux) + 1));
	strcpy(pagina[0].page->description, aux);

	pagina[0].page->id = 0;

	strcpy(pagina[0].page->url, "https://acs.pub.ro/");

	tab_0->tab->id = 0;
	tab_0->tab->currentPage = pagina[0].page;

	s->tab = NULL;
	s->next = tab_0;
	tab_0->next = s;
	tab_0->prev = s;
	s->prev = tab_0;

	browser->current = tab_0->tab;

	// fac stivele tabului curent sa pointeze la NULL
	browser->current->backwardStack = NULL;
	browser->current->forwardStack = NULL;

	return browser;
}

// fac un tab nou
struct browser *NEW_TAB(struct browser *browser, int *id)
{
	struct tabsList *new_tab = malloc(sizeof(struct tabsList));
	struct tabsList *s = &browser->list;
	new_tab->tab = malloc(sizeof(struct tab));

	new_tab->tab->id = (*id)++;
	new_tab->tab->currentPage = pagina[0].page;
	new_tab->tab->backwardStack = NULL;
	new_tab->tab->forwardStack = NULL;

	// facem legaturile
	new_tab->next = s;
	new_tab->prev = s->prev;
	s->prev->next = new_tab;
	s->prev = new_tab;

	browser->current = new_tab->tab;
	return browser;
}

// inchidem tabul curent
struct browser *CLOSE(struct browser *browser, FILE *fisier_out)
{
	struct tabsList *s = &browser->list;
	struct tabsList *aux = s->next;

	// caut cu aux tabul curent
	while (aux->tab != browser->current)
		aux = aux->next;
	// daca se vrea sa se inchida tab 0
	if (aux->tab == s->next->tab) {
		fprintf(fisier_out, "403 Forbidden\n");
		return browser;
	} else {
		// facem legaturile
		aux->prev->next = aux->next;
		aux->next->prev = aux->prev;

		browser->current = aux->prev->tab;
		// eliberam stivele backward si forward alaturi de ce contin
		while (aux->tab->forwardStack != NULL) {
			struct stack *temp = aux->tab->forwardStack;
			aux->tab->forwardStack = aux->tab->forwardStack->next;
			free(temp);
		}
		free(aux->tab->forwardStack);
		while (aux->tab->backwardStack != NULL) {
			struct stack *temp = aux->tab->backwardStack;
			aux->tab->backwardStack = aux->tab->backwardStack->next;
			free(temp);
		}
		free(aux->tab->backwardStack);
		// eliberam si tabul curent
		free(aux->tab);
		free(aux);
	}
	return browser;
}

// mutam tabul curent la dreapta
struct browser *NEXT(struct browser *browser)
{
	struct tabsList *s = &browser->list;
	struct tabsList *aux = s->next;

	// cautam tabul curent
	while (aux->tab != browser->current)
		aux = aux->next;
	if (aux->next == s) {
		browser->current = s->next->tab;
	} else
		browser->current = aux->next->tab;
	return browser;
}

// mutam tabul curent la stanga
struct browser *PREV(struct browser *browser)
{
	struct tabsList *s = &browser->list;
	struct tabsList *aux = s->next;

	// cautam tabul curent
	while (aux->tab != browser->current)
		aux = aux->next;
	if (aux->prev == s) {
		browser->current = s->prev->tab;
	} else
		browser->current = aux->prev->tab;
	return browser;
}

// deschidem tab <index>
struct browser *OPEN(struct browser *browser, int index, FILE *fisier_out)
{
	struct tabsList *s = &browser->list;
	struct tabsList *aux = s->next;

	// verific daca index > id-ul ultimului tab din lista
	if (index > s->prev->tab->id) {
		fprintf(fisier_out, "403 Forbidden\n");
		return browser;
	} else {
		// verificam daca tabul nu a fost inchis
		while (index != aux->tab->id) {
			if (aux->tab->id > index) {
				fprintf(fisier_out, "403 Forbidden\n");
				return browser;
			}
			aux = aux->next;
		}
		browser->current = aux->tab;
	}
	return browser;
}

// deschidem pagina <index> in tabul curent
struct browser *PAGE(struct browser *browser, int index, FILE *fisier_out)
{
	int ok = 0;
	// salvam pagina curenta
	struct page *temp = browser->current->currentPage;
	// cautam pagina <index> si o facem pagina curenta
	for (int i = 0; i <= 49; i++) {
		if (pagina[i].page != NULL)
			if (pagina[i].page->id == index) {
				ok = 1;
				browser->current->currentPage = pagina[i].page;
				break;
			}
	}
	// daca nu exista pagina respectiva
	if (ok == 0) {
		fprintf(fisier_out, "403 Forbidden\n");
		return browser;
	}
	// bagam in stiva backward pagina salvata in temp
	struct stack *new = malloc(sizeof(struct stack));
	if (browser->current->backwardStack == NULL) {
		new->pagina = temp;
		new->next = NULL;
	} else {
		new->pagina = temp;
		new->next = browser->current->backwardStack;
	}
	browser->current->backwardStack = new;
	// stergem elementele din forward (daca exista)
	while (browser->current->forwardStack != NULL) {
		struct stack *temp = browser->current->forwardStack;
		browser->current->forwardStack = browser->current->forwardStack->next;
		// eliberam memoria
		free(temp);
	}
	return browser;
}

// schimbam pagina curenta cu cea din varful stivei backward
struct browser *BACKWARD(struct browser *browser, FILE *fisier_out)
{
	// daca nu exista pagini in stiva backward
	if (browser->current->backwardStack == NULL) {
		fprintf(fisier_out, "403 Forbidden\n");
		return browser;
	} else {
		// bagam pagina curenta in stiva forward
		struct stack *new = malloc(sizeof(struct stack));
		if (browser->current->forwardStack == NULL) {
			new->pagina = browser->current->currentPage;
			new->next = NULL;
		} else {
			new->pagina = browser->current->currentPage;
			new->next = browser->current->forwardStack;
		}
		browser->current->forwardStack = new;
		// setam pagina curenta ca fiind cea din varful stivei backward
		browser->current->currentPage = browser->current->backwardStack->pagina;
		// o eliberam din backward
		struct stack *temp = browser->current->backwardStack;
		browser->current->backwardStack = browser->current->backwardStack->next;
		free(temp);
	}
	// fprintf(fisier_out,"merge\n");
	return browser;
}

// schimbam pagina curenta cu cea din varful stivei forward
struct browser *FORWARD(struct browser *browser, FILE *fisier_out)
{
	// daca nu exista pagini in stiva forward
	if (browser->current->forwardStack == NULL) {
		fprintf(fisier_out, "403 Forbidden\n");
		return browser;
	} else {
		// bagam pagina curenta in stiva backward
		struct stack *new = malloc(sizeof(struct stack));
		if (browser->current->backwardStack == NULL) {
			new->pagina = browser->current->currentPage;
			new->next = NULL;
		} else {
			new->pagina = browser->current->currentPage;
			new->next = browser->current->backwardStack;
		}
		browser->current->backwardStack = new;
		// setam pagina curenta ca fiind cea din varful stivei forward
		browser->current->currentPage = browser->current->forwardStack->pagina;
		// o eliberam din forward
		struct stack *temp = browser->current->forwardStack;
		browser->current->forwardStack = browser->current->forwardStack->next;
		free(temp);
	}
	return browser;
}

// afisam istoricul tabului <index> (URL-uri)
void PRINT_HISTORY(struct browser *browser, int index, FILE *fisier_out)
{
	struct tabsList *sant = &browser->list;
	struct tabsList *aux = sant->next;
	// daca nu exista tabul
	if (sant->prev->tab->id < index) {
		fprintf(fisier_out, "403 Forbidden\n");
		return;
	}
	while (aux->tab->id != index) {
		aux = aux->next;
		if (aux->tab->id > index) {
			fprintf(fisier_out, "403 Forbidden\n");
			return;
		}
	}
	// afisam elementele din stiva forward in ordine inversa (de jos in sus)
	struct stack *f = aux->tab->forwardStack;
	if (f != NULL) {
		struct stack *aux1 = f;
		struct stack *cap = f;
		// stiva contine un singur element
		if (f->next == NULL) {
			fprintf(fisier_out, "%s\n", f->pagina->url);
			return;
		}
		// mai multe elemente
		while (aux1->next != NULL)
			aux1 = aux1->next;
		// cap va fi cel mai de jos element din stiva
		cap = aux1;
		fprintf(fisier_out, "%s\n", cap->pagina->url);
		while (cap != f) {
			aux1 = f;
			while (aux1->next != cap)
				aux1 = aux1->next;
			fprintf(fisier_out, "%s\n", aux1->pagina->url);
			cap = aux1;
		}
	}
	/*afisam elementul din pagina curenta si
	    elementele din stiva backward in ordine normala*/
	struct stack *s = aux->tab->backwardStack;
	fprintf(fisier_out, "%s\n", aux->tab->currentPage->url);
	while (s != NULL) {
		fprintf(fisier_out, "%s\n", s->pagina->url);
		s = s->next;
	}
	return;
}

// afisam id-urile taburilor pornind de la cel curent spre dreapta
void PRINT(struct browser *browser, FILE *fisier_out)
{
	struct tabsList *s = &browser->list;
	struct tabsList *aux = s->next;
	int ok = 0;

	while (aux->tab != browser->current)
		aux = aux->next;
	// daca ultimul tab e inainte de santinela
	if (aux->next == s && s->next->tab == browser->current) {
		fprintf(fisier_out, "%d\n", browser->current->id);
		fprintf(fisier_out, "%s\n", browser->current->currentPage->description);
		return;
	} else if (aux->next == s) {
		fprintf(fisier_out, "%d ", aux->tab->id);
		ok = 1;
	} else
		fprintf(fisier_out, "%d ", aux->tab->id);
	while (aux->next->tab != browser->current) {
		if (ok == 1)
			aux = s->next;
		else
			aux = aux->next;
		if (aux->next == s && s->next->tab == browser->current) {
			fprintf(fisier_out, "%d\n", aux->tab->id);
			fprintf(fisier_out, "%s\n",
			        browser->current->currentPage->description);
			return;
		}
		if (aux->next->tab == browser->current)
			fprintf(fisier_out, "%d\n", aux->tab->id);
		else if (aux->next == s) {
			fprintf(fisier_out, "%d ", aux->tab->id);
			ok = 1;
		} else {
			fprintf(fisier_out, "%d ", aux->tab->id);
			ok = 0;
		}
	}
	fprintf(fisier_out, "%s\n", browser->current->currentPage->description);
}

// elibereaza toata memoria alocata dinamic
void free_all(struct browser *browser)
{
	// elibereaza paginile
	for (int i = 0; i <= 49; i++) {
		if (pagina[i].page != NULL) {
			free(pagina[i].page->description);
			free(pagina[i].page);
		}
	}

	struct tabsList *s = &browser->list;
	struct tabsList *parcurgere = s->prev;
	while (parcurgere != s) {
		// eliberare stive
		struct tabsList *p = parcurgere;
		parcurgere = parcurgere->prev;
		while (p->tab->forwardStack != NULL) {
			struct stack *temp = p->tab->forwardStack;
			p->tab->forwardStack = p->tab->forwardStack->next;
			free(temp);
		}
		free(p->tab->forwardStack);
		while (p->tab->backwardStack != NULL) {
			struct stack *temp = p->tab->backwardStack;
			p->tab->backwardStack = p->tab->backwardStack->next;
			free(temp);
		}
		free(p->tab->backwardStack);
		// eliberare taburi
		free(p->tab);
		free(p);
	}
	free(browser);
}

int main(void)
{
	// creez browser-ul meu si-l aloc
	struct browser *browser;
	browser = malloc(sizeof(struct browser));
	// il initializez
	browser = initTabs(browser);

	FILE *fisier_in, *fisier_out;
	char string[200]={0}, temp[100]={0};
	int n, nr_pag;
	int id = 1;
	// deschidem fisirele
	fisier_in = fopen("tema1.in", "r");
	fisier_out = fopen("tema1.out", "w");
	// verificam daca exista fisierele
	if (fisier_in == NULL || fisier_out == NULL) {
		printf("Nu s-a deschis unul din fisiere!\n");
		return 0;
	}
	fscanf(fisier_in, "%d", &n);
	fgetc(fisier_in);
	// citesc n pagini
	for (int i = 1; i <= n; i++) {
		fscanf(fisier_in, "%d", &nr_pag);
		fgetc(fisier_in);

		pagina[nr_pag].page = (struct page *)malloc(sizeof(struct page));
		pagina[nr_pag].page->id = nr_pag;

		fgets(pagina[nr_pag].page->url, sizeof(pagina[nr_pag].page->url),
		      fisier_in);
		pagina[nr_pag].page->url[strcspn(pagina[nr_pag].page->url, "\n")] =
		    '\0';

		fgets(string, sizeof(string), fisier_in);
		string[strcspn(string, "\n")] = '\0';

		pagina[nr_pag].page->description =
		    malloc(sizeof(char) * (strlen(string) + 1));

		strcpy(pagina[nr_pag].page->description, string);
	}
	fscanf(fisier_in, "%d", &n);
	fgetc(fisier_in);
	// citim n instructiuni
	for (int i = 1; i <= n; i++) {
		fgets(string, sizeof(string), fisier_in);
		string[strcspn(string, "\n")] = '\0';
		// verificam daca e instructiune simpla
		// instructiune simpla = doar un cuvant
		if (strcmp(string, "NEW_TAB") == 0)
			browser = NEW_TAB(browser, &id);
		else if (strcmp(string, "CLOSE") == 0)
			browser = CLOSE(browser, fisier_out);
		else if (strcmp(string, "NEXT") == 0)
			browser = NEXT(browser);
		else if (strcmp(string, "PREV") == 0)
			browser = PREV(browser);
		else if (strcmp(string, "PRINT") == 0)
			PRINT(browser, fisier_out);
		else if (strcmp(string, "BACKWARD") == 0)
			browser = BACKWARD(browser, fisier_out);
		else if (strcmp(string, "FORWARD") == 0 ||
		         strcmp(string, "FORWARD ") == 0)
			browser = FORWARD(browser, fisier_out);
		else {
			// daca nu e simpla
			char *p = strtok(string, " ");
			strcpy(temp, p);
			p = strtok(NULL, " ");
			int index = atoi(p);
			if (strcmp(temp, "OPEN") == 0)
				browser = OPEN(browser, index, fisier_out);
			else if (strcmp(temp, "PAGE") == 0)
				browser = PAGE(browser, index, fisier_out);
			else if (strcmp(temp, "PRINT_HISTORY") == 0)
				PRINT_HISTORY(browser, index, fisier_out);
		}
	}
	// eliberam memoria
	free_all(browser);
	// inchidem fisierele
	fclose(fisier_in);
	fclose(fisier_out);
	return 0;
}
