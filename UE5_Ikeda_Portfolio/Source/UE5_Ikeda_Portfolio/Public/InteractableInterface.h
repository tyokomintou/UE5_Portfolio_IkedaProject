#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "InteractableInterface.generated.h"

UINTERFACE( MinimalAPI, Blueprintable )
class UInteractableInterface : public UInterface {
	GENERATED_BODY( )
};

class UE5_IKEDA_PORTFOLIO_API IInteractableInterface {
	GENERATED_BODY( )

public:
	//右クリック用
	UFUNCTION( BlueprintNativeEvent, BlueprintCallable, Category = "Interaction" )
	void Interact( AActor* Interactor );

	//Eキーでのインタラクト用
	UFUNCTION( BlueprintNativeEvent, BlueprintCallable, Category = "Interaction" )
	void InteractEKey( AActor* Interactor );

	//フォーカスが合った瞬間に呼ばれる
	UFUNCTION( BlueprintNativeEvent, BlueprintCallable, Category = "Interaction" )
	void BeginFocus( );

	//フォーカスが外れた瞬間に呼ばれる
	UFUNCTION( BlueprintNativeEvent, BlueprintCallable, Category = "Interaction" )
	void EndFocus( );
};