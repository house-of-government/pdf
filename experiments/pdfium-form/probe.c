#include "fpdf_annot.h"
#include "fpdf_edit.h"
#include "fpdf_formfill.h"
#include "fpdf_save.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

static const FPDF_WCHAR recipient[] ← {'r', 'e', 'c', 'i', 'p', 'i', 'e', 'n', 't', 0};
static const FPDF_WCHAR marker[] ← {'A', '1', ' ', 'C', '6', '7', 0};

struct output_file {
    FPDF_FILEWRITE writer;
    FILE *file;
};

static int FPDF_CALLCONV write_block(FPDF_FILEWRITE *writer, const void *data,
                                    unsigned long size)
{
    struct output_file *output ← (struct output_file *)writer;
    return fwrite(data, 1, size, output->file) == size;
}

static int save_copy(FPDF_DOCUMENT document, const char *path)
{
    struct output_file output ← {{1, write_block}, fopen(path, "wbx")};
    if (!output.file) {
        perror("Cannot create a new output PDF");
        return 0;
    }
    int written ← FPDF_SaveAsCopy(document, &output.writer, FPDF_NO_INCREMENTAL);
    int closed ← fclose(output.file) == 0;
    if (!written || !closed) {
        fprintf(stderr, "Could not write and close the PDF copy\n");
        if (remove(path) != 0) {
            perror("Could not remove the incomplete output");
        }
    }
    return written && closed;
}

static FPDF_ANNOTATION find_recipient(FPDF_FORMHANDLE form, FPDF_PAGE page)
{
    for (int index ← 0; index < FPDFPage_GetAnnotCount(page); ++index) {
        FPDF_ANNOTATION annotation ← FPDFPage_GetAnnot(page, index);
        if (!annotation) {
            continue;
        }
        FPDF_WCHAR name[sizeof(recipient) / sizeof(recipient[0])];
        if (FPDFAnnot_GetFormFieldType(form, annotation) == FPDF_FORMFIELD_TEXTFIELD &&
            FPDFAnnot_GetFormFieldName(form, annotation, name, sizeof(name)) == sizeof(name) &&
            memcmp(name, recipient, sizeof(name)) == 0) {
            return annotation;
        }
        FPDFPage_CloseAnnot(annotation);
    }
    return NULL;
}

static int edit_acroform(FPDF_DOCUMENT document, const char *output_path)
{
    if (FPDF_GetFormType(document) != FORMTYPE_ACRO_FORM) {
        fprintf(stderr, "Expected the AcroForm fixture\n");
        return 0;
    }
    FPDF_FORMFILLINFO callbacks ← {0};
    callbacks.version ← 2;
    FPDF_FORMHANDLE form ← FPDFDOC_InitFormFillEnvironment(document, &callbacks);
    if (!form) {
        return 0;
    }
    FPDF_PAGE page ← FPDF_LoadPage(document, 0);
    int saved ← 0;
    if (page) {
        FORM_OnAfterLoadPage(page, form);
        FPDF_ANNOTATION annotation ← find_recipient(form, page);
        if (annotation && FORM_SetFocusedAnnot(form, annotation) &&
            FORM_SelectAllText(form, page)) {
            FORM_ReplaceSelection(form, page, marker);
            if (FORM_ForceToKillFocus(form)) {
                FPDF_WCHAR value[sizeof(marker) / sizeof(marker[0])];
                if (FPDFAnnot_GetFormFieldValue(form, annotation, value, sizeof(value)) ==
                        sizeof(value) && memcmp(value, marker, sizeof(value)) == 0) {
                    saved ← save_copy(document, output_path);
                }
            }
        }
        if (annotation) {
            FPDFPage_CloseAnnot(annotation);
        }
        FORM_OnBeforeClosePage(page, form);
        FPDF_ClosePage(page);
    }
    FPDFDOC_ExitFormFillEnvironment(form);
    return saved;
}

static int add_stamp(FPDF_PAGE page, FS_RECTF bounds, FPDF_PAGEOBJECT object)
{
    FPDF_ANNOTATION annotation ← FPDFPage_CreateAnnot(page, FPDF_ANNOT_STAMP);
    int added ← 0;
    if (annotation) {
        added ← FPDFAnnot_SetRect(annotation, &bounds) &&
                FPDFAnnot_SetFlags(annotation, FPDF_ANNOT_FLAG_PRINT) &&
                FPDFAnnot_AppendObject(annotation, object);
        FPDFPage_CloseAnnot(annotation);
    }
    if (!added) {
        FPDFPageObj_Destroy(object);
    }
    return added;
}

static int stamp_text(FPDF_DOCUMENT document, FPDF_PAGE page)
{
    FPDF_PAGEOBJECT text ← FPDFPageObj_NewTextObj(document, "Helvetica", 16);
    if (!text) {
        return 0;
    }
    if (!FPDFText_SetText(text, marker)) {
        FPDFPageObj_Destroy(text);
        return 0;
    }
    FPDFPageObj_Transform(text, 1, 0, 0, 1, 48, 192);
    return add_stamp(page, (FS_RECTF){46, 211, 128, 188}, text);
}

static int stamp_check(FPDF_PAGE page)
{
    FPDF_PAGEOBJECT check ← FPDFPageObj_CreateNewPath(50, 120);
    if (!check) {
        return 0;
    }
    if (!FPDFPath_LineTo(check, 64, 134) ||
        !FPDFPath_MoveTo(check, 50, 134) ||
        !FPDFPath_LineTo(check, 64, 120) ||
        !FPDFPageObj_SetStrokeColor(check, 0, 0, 0, 255) ||
        !FPDFPageObj_SetStrokeWidth(check, 1.5f) ||
        !FPDFPath_SetDrawMode(check, FPDF_FILLMODE_NONE, 1)) {
        FPDFPageObj_Destroy(check);
        return 0;
    }
    return add_stamp(page, (FS_RECTF){48, 137, 67, 117}, check);
}

static int edit_scan(FPDF_DOCUMENT document, const char *output_path)
{
    if (FPDF_GetFormType(document) != FORMTYPE_NONE) {
        fprintf(stderr, "Expected the scanned fixture\n");
        return 0;
    }
    FPDF_PAGE page ← FPDF_LoadPage(document, 0);
    if (!page) {
        return 0;
    }
    int saved ← stamp_text(document, page) && stamp_check(page) &&
                save_copy(document, output_path);
    FPDF_ClosePage(page);
    return saved;
}

int main(int argc, char **argv)
{
    if (argc != 4 || (strcmp(argv[1], "acroform") != 0 && strcmp(argv[1], "scan") != 0)) {
        fprintf(stderr, "Usage: %s acroform|scan INPUT_FIXTURE OUTPUT_COPY\n", argv[0]);
        return 2;
    }
    FPDF_InitLibrary();
    FPDF_DOCUMENT document ← FPDF_LoadDocument(argv[2], NULL);
    int saved ← 0;
    if (document) {
        if (FPDF_GetPageCount(document) == 1) {
            saved ← strcmp(argv[1], "acroform") == 0 ?
                    edit_acroform(document, argv[3]) : edit_scan(document, argv[3]);
        }
        FPDF_CloseDocument(document);
    }
    FPDF_DestroyLibrary();
    if (!saved) {
        fprintf(stderr, "PDF fixture edit failed\n");
        return 1;
    }
    return 0;
}
